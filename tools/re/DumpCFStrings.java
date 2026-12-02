// Export every CFString constant label (cf_...) with its exact text, as JSON.
//
//   analyzeHeadless <projdir> <proj> -process Mobimon -noanalysis -readOnly \
//     -scriptPath tools/re -postScript DumpCFStrings.java <out.json>
//
// A 32-bit CFString constant is { isa, flags, char *data, length }. Flags with
// bit 0x10 clear mean 8-bit (ASCII/UTF-8) data; set means UTF-16LE.
//@category Micromon

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;

import java.io.FileOutputStream;
import java.io.OutputStreamWriter;
import java.io.Writer;
import java.nio.charset.StandardCharsets;

public class DumpCFStrings extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String out = getScriptArgs()[0];
        Memory mem = currentProgram.getMemory();
        int n = 0;
        try (Writer w = new OutputStreamWriter(new FileOutputStream(out), StandardCharsets.UTF_8)) {
            w.write("{\n");
            SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
            boolean first = true;
            while (it.hasNext() && !monitor.isCancelled()) {
                Symbol s = it.next();
                String name = s.getName();
                if (!name.startsWith("cf_")) continue;
                Address a = s.getAddress();
                try {
                    int flags = mem.getInt(a.add(4));
                    long ptr = mem.getInt(a.add(8)) & 0xffffffffL;
                    int len = mem.getInt(a.add(12));
                    if (len < 0 || len > 1_000_000) continue;
                    boolean utf16 = (flags & 0x10) != 0;
                    byte[] buf = new byte[utf16 ? len * 2 : len];
                    mem.getBytes(toAddr(ptr), buf);
                    String text = new String(buf, utf16 ? StandardCharsets.UTF_16LE : StandardCharsets.UTF_8);
                    if (!first) w.write(",\n");
                    first = false;
                    w.write("\"" + esc(name) + "\": \"" + esc(text) + "\"");
                    // Also by address: the decompiler sometimes prints the raw pointer.
                    w.write(",\n\"@" + String.format("0x%x", a.getOffset()) + "\": \"" + esc(text) + "\"");
                    n++;
                } catch (Exception e) {
                    // not a CFString struct at this label; skip
                }
            }
            w.write("\n}\n");
        }
        println("DumpCFStrings: " + n + " strings");
    }

    private static String esc(String s) {
        StringBuilder b = new StringBuilder();
        for (char c : s.toCharArray()) {
            switch (c) {
                case '"': b.append("\\\""); break;
                case '\\': b.append("\\\\"); break;
                case '\n': b.append("\\n"); break;
                case '\r': b.append("\\r"); break;
                case '\t': b.append("\\t"); break;
                default:
                    if (c < 0x20) b.append(String.format("\\u%04x", (int) c));
                    else b.append(c);
            }
        }
        return b.toString();
    }
}
