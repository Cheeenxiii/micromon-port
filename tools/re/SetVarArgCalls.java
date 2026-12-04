// Recover the real argument count of variadic message sends.
//
// Format calls ([NSString stringWithFormat:@"%d", n], appendFormat:, ...): the
// Foundation methods are already varargs, but the decompiler only lists the extra
// arguments it sees being set up for the call; a value left in r3 by an earlier
// instruction (often the result of the previous message) is dropped, and
// [NSString stringWithFormat:@"%d"] comes out with no number. The format string
// is a CFString constant at the call site, so the count is one per conversion.
//
// nil-terminated lists ([CCSequence actions:a, b, nil], arrayWithObjects:, ...):
// SetVarArgs.java fixes most of them. The decompiler still loses the end of the
// list when it takes the outgoing stack slots for locals of a large frame, or
// when it merges the calls of two branches. For those, the instructions before
// the call are read back to the nil (r2/r3, then the words stored at [sp],
// [sp+4], ...) and the count is left in a comment at the call for lift.py.
//
// Run after SetVarArgs.java and before DecompileList.java, in the same -readOnly run.
// An optional argument limits it to the methods of a DecompileList list.
//@category Micromon

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.DataType;
import ghidra.program.model.data.DoubleDataType;
import ghidra.program.model.data.FunctionDefinitionDataType;
import ghidra.program.model.data.LongLongDataType;
import ghidra.program.model.data.ParameterDefinition;
import ghidra.program.model.data.ParameterDefinitionImpl;
import ghidra.program.model.data.PointerDataType;
import ghidra.program.model.data.Undefined4DataType;
import ghidra.program.model.listing.CommentType;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.pcode.HighFunction;
import ghidra.program.model.pcode.HighFunctionDBUtil;
import ghidra.program.model.pcode.PcodeOp;
import ghidra.program.model.pcode.PcodeOpAST;
import ghidra.program.model.pcode.Varnode;
import ghidra.program.model.symbol.Reference;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.Iterator;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class SetVarArgCalls extends GhidraScript {
    // selector -> index of the format among the message's own arguments (after self, _cmd)
    private static final Map<String, Integer> FORMAT_SELECTORS = Map.of(
        "stringWithFormat:", 0, "initWithFormat:", 0, "appendFormat:", 0,
        "stringByAppendingFormat:", 0, "localizedStringWithFormat:", 0,
        "predicateWithFormat:", 0, "raise:format:", 1);
    // nil-terminated selectors -> number of fixed arguments before the list
    private static final Map<String, Integer> NIL_SELECTORS = Map.ofEntries(
        Map.entry("actions:", 1), Map.entry("menuWithItems:", 1), Map.entry("arrayWithObjects:", 1),
        Map.entry("initWithObjects:", 1), Map.entry("setWithObjects:", 1),
        Map.entry("dictionaryWithObjectsAndKeys:", 1), Map.entry("initWithObjectsAndKeys:", 1),
        Map.entry("layerWithLayers:", 1), Map.entry("initWithLayers:", 1),
        Map.entry("alignItemsInColumns:", 1), Map.entry("alignItemsInRows:", 1),
        Map.entry("itemWithTarget:selector:items:", 3), Map.entry("initWithTarget:selector:items:", 3));
    private static final Pattern STR = Pattern.compile("str(?:\\.w)? (r\\d+|lr|r12|ip),\\[sp(?:,#(0x[0-9a-f]+|\\d+))?\\]");
    private static final Pattern STRD = Pattern.compile("strd (r\\d+),(r\\d+),\\[sp(?:,#(0x[0-9a-f]+|\\d+))?\\]");
    private static final Pattern STM = Pattern.compile("stm(?:ia)?(?:\\.w)? sp,\\{([^}]*)\\}");
    private static final Pattern ZERO = Pattern.compile("movs?(?:\\.w)? (r\\d+),#0x0");
    private static final Pattern SPEC = Pattern.compile(
        "%(?:%|[-+ #0-9.]*(\\*)?[-+ #0-9.]*(hh|h|ll|l|q|L|z|t|j)?([@diouxXeEfgGcsSpaAC]))");

    // lift.py reads this comment: the message it precedes has this many arguments before its nil.
    static final String NIL_MARK = "varargs: %d arguments before the nil";

    private Memory mem;
    private DataType id;

    private DataType idType() {
        if (id == null) id = namedType("ID");
        return id;
    }

    // The program's own ObjC typedef (ID, SEL), so the decompiler prints no casts.
    private DataType namedType(String name) {
        List<DataType> found = new ArrayList<>();
        currentProgram.getDataTypeManager().findDataTypes(name, found);
        return found.isEmpty() ? PointerDataType.dataType : found.get(0);
    }

    @Override
    protected void run() throws Exception {
        mem = currentProgram.getMemory();
        MemoryBlock selrefs = mem.getBlock("__objc_selrefs");
        if (selrefs == null) {
            printerr("SetVarArgCalls: no __objc_selrefs section");
            return;
        }
        Set<Function> funcs = new LinkedHashSet<>();
        for (Address a = selrefs.getStart(); a.compareTo(selrefs.getEnd()) < 0; a = a.add(4)) {
            String sel = cstr(toAddr(mem.getInt(a) & 0xffffffffL));
            if (sel == null || !(FORMAT_SELECTORS.containsKey(sel) || NIL_SELECTORS.containsKey(sel))) continue;
            for (Reference r : getReferencesTo(a)) {
                Function f = getFunctionContaining(r.getFromAddress());
                if (f != null) funcs.add(f);
            }
        }

        String[] args = getScriptArgs();
        if (args.length > 0) {  // optional: only the methods of a DecompileList list
            Set<Address> keep = new java.util.HashSet<>();
            for (String line : java.nio.file.Files.readAllLines(java.nio.file.Path.of(args[0]))) {
                String[] fl = line.split("\t");
                if (fl.length > 0 && fl[0].startsWith("0x")) keep.add(toAddr(Long.parseLong(fl[0].substring(2), 16)));
            }
            funcs.removeIf(fn -> !keep.contains(fn.getEntryPoint()));
        }

        DecompInterface ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.toggleCCode(false);
        ifc.toggleSyntaxTree(true);
        ifc.setSimplificationStyle("decompile");
        ifc.openProgram(currentProgram);
        int calls = 0, fixed = 0, lists = 0, listsFixed = 0;
        for (Function f : funcs) {
            if (monitor.isCancelled()) break;
            DecompileResults res = ifc.decompileFunction(f, 1800, monitor);
            HighFunction hf = res == null ? null : res.getHighFunction();
            if (hf == null) continue;
            Iterator<PcodeOpAST> ops = hf.getPcodeOps();
            while (ops.hasNext()) {
                PcodeOpAST op = ops.next();
                if (op.getOpcode() != PcodeOp.CALL || op.getNumInputs() < 3) continue;
                String sel = constString(op.getInput(2));
                if (sel != null && NIL_SELECTORS.containsKey(sel)) {
                    lists++;
                    if (fixNilList(f, op, NIL_SELECTORS.get(sel))) listsFixed++;
                    continue;
                }
                Integer fmtIndex = sel == null ? null : FORMAT_SELECTORS.get(sel);
                if (fmtIndex == null || op.getNumInputs() < 4 + fmtIndex) continue;
                String fmt = cfstring(op.getInput(3 + fmtIndex));
                if (fmt == null) continue;
                calls++;
                List<DataType> extra = varargTypes(fmt);
                int have = op.getNumInputs() - 1 - 2 - (fmtIndex + 1);
                if (have == extra.size()) continue;
                override(f, op, fmtIndex + 1, extra);
                fixed++;
            }
        }
        ifc.dispose();
        println("SetVarArgCalls: " + funcs.size() + " functions; " + calls + " format calls, " + fixed
            + " given an exact prototype; " + lists + " nil-terminated lists, " + listsFixed + " counted from the ARM");
    }

    private void override(Function f, PcodeOp op, int nfixed, List<DataType> extra) throws Exception {
        FunctionDefinitionDataType sig = new FunctionDefinitionDataType(
            ghidra.program.model.data.CategoryPath.ROOT, "varargcall", currentProgram.getDataTypeManager());
        List<ParameterDefinition> params = new ArrayList<>();
        DataType ptr = idType();
        params.add(new ParameterDefinitionImpl("self", ptr, null));
        params.add(new ParameterDefinitionImpl("op", namedType("SEL"), null));
        for (int k = 0; k < nfixed; k++) params.add(new ParameterDefinitionImpl("arg" + k, ptr, null));
        for (int k = 0; k < extra.size(); k++) params.add(new ParameterDefinitionImpl("va" + k, extra.get(k), null));
        sig.setArguments(params.toArray(new ParameterDefinition[0]));
        sig.setReturnType(ptr);
        sig.setCallingConvention(f.getCallingConventionName());
        HighFunctionDBUtil.writeOverride(f, op.getSeqnum().getTarget(), sig);
    }

    // A list the decompiler already ends with nil is left alone. Otherwise the argument
    // words are read back from the instructions before the call, up to the first nil.
    private boolean fixNilList(Function f, PcodeOp op, int nfixed) throws Exception {
        for (int k = 3 + nfixed; k < op.getNumInputs(); k++) {
            if (isZero(op.getInput(k))) return false;
        }
        if (nfixed == 1 && op.getNumInputs() == 4 && isZero(op.getInput(3))) {
            return false;  // empty list: [CCMenu menuWithItems:nil]
        }
        int n = listLength(op.getSeqnum().getTarget(), nfixed);
        if (n < 0) return false;
        // A prototype override would make the decompiler rename the merged values of
        // calls shared by several branches, so the count goes into a comment instead.
        Address at = op.getSeqnum().getTarget();
        String mark = String.format(NIL_MARK, nfixed + n);
        String old = currentProgram.getListing().getComment(CommentType.PRE, at);
        if (old == null || !old.contains(mark)) {
            currentProgram.getListing().setComment(at, CommentType.PRE, (old == null ? "" : old + "\n") + mark);
        }
        return true;
    }

    // Number of list items before the nil, or -1 when the code before the call does not show it.
    private int listLength(Address call, int nfixed) {
        List<Instruction> window = new ArrayList<>();
        Instruction ins = getInstructionAt(call);
        if (ins == null || hasJumpIn(ins)) return -1;  // a call shared by several branches
        for (int k = 0; k < 64 && ins != null; k++) {
            Instruction prev = ins.getPrevious();
            if (prev == null) break;
            if (prev.getFlowType().isJump() && !prev.getFlowType().isConditional()) break;
            if (prev.getFlowType().isTerminal()) break;
            window.add(0, prev);
            ins = prev;
            if (hasJumpIn(prev)) break;  // start of a basic block
        }
        Map<String, Boolean> regZero = new HashMap<>();  // register -> holds 0 (absent: unknown)
        Map<Integer, Boolean> slotZero = new HashMap<>();  // outgoing stack word -> is 0 (null: unknown)
        for (Instruction i : window) {
            String t = i.toString().toLowerCase();
            Matcher m;
            if (i.getFlowType().isCall()) {
                for (String r : new String[] {"r0", "r1", "r2", "r3", "r12", "lr"}) regZero.put(r, false);
                slotZero.clear();
                continue;
            }
            if ((m = STR.matcher(t)).matches()) {
                slotZero.put(imm(m.group(2)), regZero.get(m.group(1)));
                continue;
            }
            if ((m = STRD.matcher(t)).matches()) {
                int off = imm(m.group(3));
                slotZero.put(off, regZero.get(m.group(1)));
                slotZero.put(off + 4, regZero.get(m.group(2)));
                continue;
            }
            if ((m = STM.matcher(t)).matches()) {
                int off = 0;
                for (String r : m.group(1).split(",")) {
                    slotZero.put(off, regZero.get(r.trim()));
                    off += 4;
                }
                continue;
            }
            if (t.contains("sp") && (t.startsWith("push") || t.startsWith("sub") || t.startsWith("add sp"))) {
                slotZero.clear();
            }
            m = ZERO.matcher(t);
            String zeroReg = m.matches() ? m.group(1) : null;
            for (Object o : i.getResultObjects()) {
                String r = o.toString().toLowerCase();
                regZero.put(r, r.equals(zeroReg));
            }
        }
        // The list starts after the fixed arguments: r2, r3, then [sp], [sp+4], ...
        int count = 0;
        for (int slot = 2 + nfixed; slot < 4 + 32; slot++) {
            int off = (slot - 4) * 4;
            Boolean z = slot < 4 ? regZero.get("r" + slot) : slotZero.get(off);
            if (z == null) return -1;  // not set in the visible code, or from a register set earlier
            if (z) return count;
            count++;
        }
        return -1;
    }

    private boolean hasJumpIn(Instruction i) {
        for (Reference r : getReferencesTo(i.getAddress())) {
            if (r.getReferenceType().isJump()) return true;
        }
        return false;
    }

    private static int imm(String s) {
        if (s == null) return 0;
        return s.startsWith("0x") ? Integer.parseInt(s.substring(2), 16) : Integer.parseInt(s);
    }

    // One data type per conversion: softfp passes a double (and a long long) in two words.
    private static List<DataType> varargTypes(String fmt) {
        List<DataType> out = new ArrayList<>();
        Matcher m = SPEC.matcher(fmt);
        while (m.find()) {
            if (m.group().equals("%%")) continue;
            if (m.group(1) != null) out.add(Undefined4DataType.dataType);
            String len = m.group(2), conv = m.group(3);
            if ("eEfgGaA".contains(conv)) out.add(DoubleDataType.dataType);
            else if ("ll".equals(len) || "q".equals(len)) out.add(LongLongDataType.dataType);
            else out.add(Undefined4DataType.dataType);
        }
        return out;
    }

    // Follow COPY/CAST (and PTRSUB(0, addr), the address of a global) back to a constant, or null.
    // Large methods cache selectors in stack slots: those reach the call through INDIRECT
    // (a call that may have changed the slot) and MULTIEQUAL (a join of branches) ops whose
    // inputs all hold the same constant.
    private static Varnode constant(Varnode v) {
        return constant(v, new java.util.HashSet<>(), 0);
    }

    private static Varnode constant(Varnode v, Set<Varnode> seen, int depth) {
        if (v == null || depth > 64) return null;
        if (v.isConstant()) return v;
        if (!seen.add(v)) return CYCLE;
        PcodeOp d = v.getDef();
        if (d == null) return null;
        switch (d.getOpcode()) {
            case PcodeOp.PTRSUB:
                return d.getInput(0).isConstant() && d.getInput(0).getOffset() == 0
                    ? constant(d.getInput(1), seen, depth + 1) : null;
            case PcodeOp.COPY:
            case PcodeOp.CAST:
            case PcodeOp.INDIRECT:
                return constant(d.getInput(0), seen, depth + 1);
            case PcodeOp.MULTIEQUAL: {
                Varnode found = null;
                for (int k = 0; k < d.getNumInputs(); k++) {
                    Varnode c = constant(d.getInput(k), seen, depth + 1);
                    if (c == null) return null;
                    if (c == CYCLE) continue;
                    if (found != null && found.getOffset() != c.getOffset()) return null;
                    found = c;
                }
                return found == null ? CYCLE : found;
            }
            default:
                return null;
        }
    }

    // Marks a loop back to a varnode already being followed (ignored by MULTIEQUAL).
    private static final Varnode CYCLE = new Varnode(
        ghidra.program.model.address.Address.NO_ADDRESS, 4);

    private static boolean isZero(Varnode v) {
        Varnode c = constant(v);
        return c != null && c != CYCLE && c.isConstant() && c.getOffset() == 0;
    }

    private String constString(Varnode v) {
        v = constant(v);
        if (v == null || v == CYCLE) return null;
        Address a = toAddr(v.getOffset());
        String s = cstr(a);
        if (s != null && s.matches("[A-Za-z_][\\w:]*")) return s;
        try {  // a selector reference rather than the name itself
            return cstr(toAddr(mem.getInt(a) & 0xffffffffL));
        } catch (Exception e) {
            return null;
        }
    }

    // CFString constant: isa, flags, chars, length.
    private String cfstring(Varnode v) {
        v = constant(v);
        if (v == null || v == CYCLE) return null;
        try {
            return cstr(toAddr(mem.getInt(toAddr(v.getOffset()).add(8)) & 0xffffffffL));
        } catch (Exception e) {
            return null;
        }
    }

    private String cstr(Address a) {
        try {
            MemoryBlock b = mem.getBlock(a);
            if (b == null || !b.isInitialized()) return null;
            StringBuilder sb = new StringBuilder();
            for (int k = 0; k < 4096; k++) {
                byte c = mem.getByte(a.add(k));
                if (c == 0) return sb.toString();
                sb.append((char) (c & 0xff));
            }
        } catch (Exception e) {
            // not a string
        }
        return null;
    }
}
