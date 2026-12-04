// Mark the variadic functions of the binary as varargs.
//
// The Objective-C analyzer points each objc_msgSend call at the method's
// implementation (a call override), and the decompiler then uses that
// method's signature, built from its type encoding. Type encodings do not
// record "...", so calls such as [CCSequence actions:a, b, c, nil] or
// [CCMenu menuWithItems:a, b, nil] lose every argument after the first.
// Once the implementation is marked varargs, the decompiler lists the extra
// arguments it finds in r2/r3 and the outgoing stack slots.
//
// Variadic functions are found from their prologue: Apple clang spills the
// unused argument registers (r1..r3) before saving anything else, so the
// first instruction is "sub sp, #4|#8|#12" followed by a push. A function
// whose fixed arguments already fill r0..r3 has no such spill; those are
// listed by selector below.
//
//   analyzeHeadless <projdir> <proj> -process Mobimon -noanalysis -readOnly \
//     -scriptPath tools/re -postScript SetVarArgs.java -postScript DecompileList.java ...
//
// With -readOnly the change only lives for that run.
//@category Micromon

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.scalar.Scalar;

import java.util.Set;

public class SetVarArgs extends GhidraScript {
    // Variadic methods whose fixed arguments use all four argument registers.
    private static final Set<String> BY_SELECTOR = Set.of(
        "itemWithTarget:selector:items:", "initWithTarget:selector:items:");

    @Override
    protected void run() throws Exception {
        int marked = 0;
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            String why = null;
            String name = f.getName();
            for (String sel : BY_SELECTOR) {
                if (name.endsWith("_" + sel + "]")) {
                    why = "selector";
                }
            }
            int spill = spillWords(f);
            if (why == null && spill > 0) {
                // A spill that does not match the declared parameters means a struct passed
                // by value across r3 and the stack, not a variadic tail.
                int declared = f.getParameterCount();
                if (declared == 0 || declared + spill == 4) {
                    why = "prologue";
                }
            }
            if (why == null || f.hasVarArgs()) continue;
            f.setVarArgs(true);
            marked++;
            println("SetVarArgs: " + f.getName(true) + " @ " + f.getEntryPoint() + " (" + why + ")");
        }
        println("SetVarArgs: " + marked + " functions marked varargs");
    }

    // Number of argument registers spilled by "sub sp, #n; push {...}" at entry, or 0.
    private int spillWords(Function f) {
        Instruction a = getInstructionAt(f.getEntryPoint());
        if (a == null || !a.getMnemonicString().startsWith("sub") || a.getNumOperands() < 2) return 0;
        if (!"sp".equals(a.getDefaultOperandRepresentation(0))) return 0;
        Object[] op = a.getOpObjects(a.getNumOperands() - 1);
        if (op.length != 1 || !(op[0] instanceof Scalar)) return 0;
        long n = ((Scalar) op[0]).getUnsignedValue();
        if (n != 4 && n != 8 && n != 12) return 0;
        Instruction b = a.getNext();
        if (b == null || !b.getMnemonicString().startsWith("push")) return 0;
        return (int) (n / 4);
    }
}
