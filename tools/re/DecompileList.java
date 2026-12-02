// Decompile a list of functions and write one file per class.
//
// Usage (headless):
//   analyzeHeadless <projdir> <proj> -process Mobimon -noanalysis -readOnly \
//     -scriptPath tools/re -postScript DecompileList.java <list.tsv> <outdir>
//
// Optional third argument: per-function timeout in seconds (default 120).
// list.tsv lines: <hex address>\t<class>\t<+|->\t<selector>
// Output: <outdir>/<class>.c with each method's decompiled C, in list order.
//@category Micromon

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.LinkedHashMap;
import java.util.Map;

public class DecompileList extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("usage: DecompileList.java <list.tsv> <outdir> [timeout seconds]");
            return;
        }
        int timeout = args.length > 2 ? Integer.parseInt(args[2]) : 120;
        File outDir = new File(args[1]);
        outDir.mkdirs();

        DecompInterface ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        ifc.setOptions(opts);
        ifc.toggleCCode(true);
        ifc.toggleSyntaxTree(false);
        ifc.setSimplificationStyle("decompile");
        if (!ifc.openProgram(currentProgram)) {
            printerr("decompiler failed to open program: " + ifc.getLastMessage());
            return;
        }

        Map<String, StringBuilder> perClass = new LinkedHashMap<>();
        int done = 0, failed = 0;
        try (BufferedReader r = new BufferedReader(new FileReader(args[0]))) {
            String line;
            while ((line = r.readLine()) != null) {
                if (monitor.isCancelled()) break;
                String[] f = line.split("\t");
                if (f.length < 4) continue;
                Address addr = toAddr(Long.parseLong(f[0].replace("0x", ""), 16));
                String cls = f[1], kind = f[2], sel = f[3];
                Function fn = getFunctionAt(addr);
                if (fn == null) {
                    disassemble(addr);
                    fn = createFunction(addr, null);
                }
                StringBuilder sb = perClass.computeIfAbsent(cls, k -> new StringBuilder());
                sb.append("// ").append(kind).append("[").append(cls).append(" ").append(sel).append("]  @ ")
                  .append(f[0]).append("\n");
                if (fn == null) {
                    sb.append("// !! no function at this address\n\n");
                    failed++;
                    continue;
                }
                DecompileResults res = ifc.decompileFunction(fn, timeout, monitor);
                if (res == null || !res.decompileCompleted()) {
                    sb.append("// !! decompile failed: ").append(res == null ? "null" : res.getErrorMessage()).append("\n\n");
                    failed++;
                    continue;
                }
                sb.append(res.getDecompiledFunction().getC()).append("\n");
                done++;
                if (done % 500 == 0) println("decompiled " + done);
            }
        }
        for (Map.Entry<String, StringBuilder> e : perClass.entrySet()) {
            String safe = e.getKey().replaceAll("[^A-Za-z0-9_+-]", "_");
            try (PrintWriter w = new PrintWriter(new FileWriter(new File(outDir, safe + ".c")))) {
                w.print(e.getValue());
            }
        }
        ifc.dispose();
        println("DecompileList: " + done + " ok, " + failed + " failed, " + perClass.size() + " classes");
    }
}
