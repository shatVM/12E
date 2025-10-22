#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

#include <Arduino.h>
#include "config.h"

class ConsoleUtils {
public:
    static void init(unsigned long baud = 115200) {
        Serial.begin(baud);
    }

    static void printHeader(const String& text) {
        Serial.println("\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        Serial.print("➤ ");
        Serial.println(text);
        Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
    }

    static void printSection(const String& text) {
        Serial.println("\n▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓");
        Serial.print("► ");
        Serial.println(text);
        Serial.println("▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓\n");
    }

    static void printSuccess(const String& text) {
        Serial.print("✓ ");
        Serial.println(text);
    }

    static void printError(const String& text) {
        Serial.print("✗ ");
        Serial.println(text);
    }

    static void printInfo(const String& text) {
        Serial.print("ℹ ");
        Serial.println(text);
    }

    static void printWarn(const String& text) {
        Serial.print("⚠ ");
        Serial.println(text);
    }

    static void printProgress(const String& text) {
        Serial.print("⟳ ");
        Serial.println(text);
    }

    static void printValue(const String& name, const String& value) {
        Serial.print("• ");
        Serial.print(name);
        Serial.print(": ");
        Serial.println(value);
    }

    // Runtime-controlled flags (backed by static locals)
    static bool& runtimeAnsiColors() { static bool v = CONSOLE_ANSI_COLORS; return v; }
    // (fixed-width table only)

    // ANSI color helpers (guarded by runtime and compile-time flag)
    static const char* CLR_RESET() { return (runtimeAnsiColors() && CONSOLE_ANSI_COLORS) ? "\x1b[0m" : ""; }
    static const char* CLR_RED() { return (runtimeAnsiColors() && CONSOLE_ANSI_COLORS) ? "\x1b[31m" : ""; }
    static const char* CLR_GREEN() { return (runtimeAnsiColors() && CONSOLE_ANSI_COLORS) ? "\x1b[32m" : ""; }
    static const char* CLR_YELLOW() { return (runtimeAnsiColors() && CONSOLE_ANSI_COLORS) ? "\x1b[33m" : ""; }
    static const char* CLR_CYAN() { return (runtimeAnsiColors() && CONSOLE_ANSI_COLORS) ? "\x1b[36m" : ""; }

    // JSON formatting removed — output raw JSON via Serial.println(json) in main

    // Print a flat JSON object as a two-column table (keys / values)
    // This will only handle shallow objects like {"a":1,"b":"x"}
    static void printJSONTable(const String &json) {
        // Very small parser: extract "key":value pairs and print fixed-width table
        Serial.println("+----------------------+----------------------+\n| Key                  | Value                |\n+----------------------+----------------------+\n");
    int i = 0;
    while (i < (int)json.length()) {
            // find next '"'
            int k1 = json.indexOf('"', i);
            if (k1 < 0) break;
            int k2 = json.indexOf('"', k1 + 1);
            if (k2 < 0) break;
            String key = json.substring(k1 + 1, k2);
            int colon = json.indexOf(':', k2);
            if (colon < 0) break;
            // value start
            int vStart = colon + 1;
            // skip spaces
            while (vStart < (int)json.length() && isWhitespace(json[vStart])) vStart++;
            String value;
            if (vStart < (int)json.length() && json[vStart] == '"') {
                int v2 = json.indexOf('"', vStart + 1);
                if (v2 < 0) v2 = (int)json.length() - 1;
                value = json.substring(vStart + 1, v2);
                i = v2 + 1;
            } else {
                // number, boolean or null — read until comma or brace
                int v2 = vStart;
                while (v2 < (int)json.length() && json[v2] != ',' && json[v2] != '}' && json[v2] != ']') v2++;
                value = json.substring(vStart, v2);
                value.trim();
                i = v2 + 1;
            }

            // print table row with padding
            String k = key;
            String v = value;
            while (k.length() < 20) k += ' ';
            while (v.length() < 20) v += ' ';
            Serial.print("| "); Serial.print(k); Serial.print(" | "); Serial.print(v); Serial.println(" |");
        }
        Serial.println("+----------------------+----------------------+\n");
    }

    // Simple serial command parser: commands are lines like
    // json raw | json pretty | json table
    // colors on | colors off
    static void parseSerialCommands() {
        if (!Serial.available()) return;
        String line = Serial.readStringUntil('\n');
        line.trim();
        line.toLowerCase();
        if (line.length() == 0) return;
        if (line.startsWith("colors ")) {
            String v = line.substring(7);
            if (v == "on") runtimeAnsiColors() = true;
            else runtimeAnsiColors() = false;
            Serial.print("ANSI colors "); Serial.println(runtimeAnsiColors() ? "ON" : "OFF");
            return;
        }
        Serial.print("Unknown command: "); Serial.println(line);
    }
};

#endif // CONSOLE_UTILS_H