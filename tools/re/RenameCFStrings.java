// Give CFString constants whose labels collide a unique, address-based label.
//
//   analyzeHeadless <projdir> <proj> -process Mobimon -noanalysis \
//     -scriptPath tools/re -postScript RenameCFStrings.java
//
// The decompiler prints labels with every non-identifier character replaced by
// '_', so short punctuation strings ("." "," "-" "=" ...) and format strings
// such as "+%d" and ":%d" all print as the same name (cf__, cf__d). Renaming
// each member of such a group to cf_a<address> keeps them apart in the C
// output; DumpCFStrings then exports the new labels with their text.
//@category Micromon

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import ghidra.program.model.symbol.SymbolTable;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

public class RenameCFStrings extends GhidraScript {
    @Override
    protected void run() throws Exception {
        SymbolTable st = currentProgram.getSymbolTable();
        Map<String, Set<Address>> groups = new HashMap<>();
        SymbolIterator it = st.getAllSymbols(true);
        while (it.hasNext() && !monitor.isCancelled()) {
            Symbol s = it.next();
            String name = s.getName();
            if (!name.startsWith("cf_") || name.matches("cf_a[0-9a-f]+")) continue;
            String key = name.replaceAll("[^A-Za-z0-9_]", "_");
            groups.computeIfAbsent(key, k -> new LinkedHashSet<>()).add(s.getAddress());
        }
        int renamed = 0, groupsHit = 0;
        for (Set<Address> addrs : groups.values()) {
            if (addrs.size() < 2) continue;
            groupsHit++;
            for (Address a : new ArrayList<>(addrs)) {
                String unique = String.format("cf_a%x", a.getOffset());
                Symbol primary = st.getPrimarySymbol(a);
                if (primary != null && primary.getName().startsWith("cf_")) {
                    primary.setName(unique, SourceType.USER_DEFINED);
                } else {
                    Symbol s = st.createLabel(a, unique, SourceType.USER_DEFINED);
                    s.setPrimary();
                }
                renamed++;
            }
        }
        println("RenameCFStrings: " + renamed + " labels in " + groupsHit + " colliding groups");
    }
}
