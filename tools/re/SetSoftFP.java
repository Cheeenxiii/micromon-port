// Switch every function to the softfp calling convention and save.
//
// iOS armv7 uses the softfp ABI (float arguments and results in r0-r3), but
// Ghidra imports Mach-O ARM code with the hard-float default, which turns float
// math into "extraout_d0" garbage. Run once after import:
//   analyzeHeadless <projdir> <proj> -process Mobimon -noanalysis \
//     -scriptPath tools/re -postScript SetSoftFP.java
//@category Micromon

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;

public class SetSoftFP extends GhidraScript {
    private static final String CC = "__stdcall_softfp";

    @Override
    protected void run() throws Exception {
        int changed = 0, failed = 0;
        for (boolean external : new boolean[] {false, true}) {
            FunctionIterator it = external
                ? currentProgram.getFunctionManager().getExternalFunctions()
                : currentProgram.getFunctionManager().getFunctions(true);
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                if (CC.equals(f.getCallingConventionName())) continue;
                try {
                    f.setCallingConvention(CC);
                    changed++;
                } catch (Exception e) {
                    failed++;
                }
            }
        }
        println("SetSoftFP: " + changed + " functions set to " + CC + ", " + failed + " failed");
    }
}
