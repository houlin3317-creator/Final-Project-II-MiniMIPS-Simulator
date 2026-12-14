#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
using namespace std;

const array<string, 32> names = {
    "$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3",
    "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
    "$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
    "$t8", "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra"
};

int reg(const string& s) {
    for (int i = 0; i < 32; ++i)
        if (s == names[i] || s == "$" + to_string(i)) return i;
    throw runtime_error("Invalid register: " + s);
}

int32_t number(const string& s) {
    size_t used = 0;
    long long n = stoll(s, &used, 10);
    if (used != s.size() || n < INT32_MIN || n > INT32_MAX)
        throw runtime_error("Invalid integer: " + s);
    return static_cast<int32_t>(n);
}

int main(int argc, char* argv[]) {
    try {
        if (argc != 2) throw runtime_error("Usage: ./simulator program.asm");
        ifstream file(argv[1]);
        if (!file) throw runtime_error("Cannot open input file");
        vector<vector<string>> program;
        unordered_map<string, size_t> labels;
        string line;
        // first pass: read program and record labels
        while (getline(file, line)) {
            line = line.substr(0, line.find('#'));
            replace(line.begin(), line.end(), ',', ' ');
            istringstream in(line);
            vector<string> tokens;
            string word;
            while (in >> word) tokens.push_back(word);
            if (tokens.empty()) continue;
            if (tokens.front().back() == ':') {
                string label = tokens.front().substr(0, tokens.front().size()-1);
                if (label.empty() || !labels.emplace(label, program.size()).second)
                    throw runtime_error("Invalid or duplicate label: " + label);
                tokens.erase(tokens.begin());
            }
            if (!tokens.empty()) program.push_back(tokens);
        }
        array<int32_t, 32> r{};
        size_t pc = 0, steps = 0;
        auto write = [&](int dest, int64_t value) {
            if (value < INT32_MIN || value > INT32_MAX)
                throw runtime_error("Signed arithmetic overflow");
            if (dest != 0) r[dest] = static_cast<int32_t>(value);
        };
        // Fetch, decode, execute, update PC.
        while (pc < program.size()) {
            if (++steps > 100000) throw runtime_error("Instruction limit reached");
            const auto& t = program[pc];
            string op = t[0];
            size_t next = pc + 1;
            auto value = [&](size_t i) { return r[reg(t.at(i))]; };
            auto target = [&](size_t i) { return labels.at(t.at(i)); };
            cout << "PC " << pc << ":";
            for (const auto& token : t) cout << ' ' << token;
            cout << '\n';
            if (op == "li" && t.size() == 3)
                write(reg(t[1]), number(t[2]));
            else if (op == "add" && t.size() == 4)
                write(reg(t[1]), int64_t(value(2)) + value(3));
            else if (op == "addi" && t.size() == 4) {
                int32_t imm = number(t[3]);
                if (imm < -32768 || imm > 32767) throw runtime_error("addi immediate out of range");
                write(reg(t[1]), int64_t(value(2)) + imm);
            } else if (op == "sub" && t.size() == 4)
                write(reg(t[1]), int64_t(value(2)) - value(3));
            else if (op == "slt" && t.size() == 4)
                write(reg(t[1]), value(2) < value(3));
            else if (op == "beq" && t.size() == 4) {
                size_t dest = target(3);
                if (value(1) == value(2)) next = dest;
            } else if (op == "bne" && t.size() == 4) {
                size_t dest = target(3);
                if (value(1) != value(2)) next = dest;
            } else if (op == "j" && t.size() == 2)
                next = target(1);
            else throw runtime_error("Unsupported or malformed instruction: " + op);
            pc = next;
        }
        cout << "\nFinal registers:\n";
        for (int i = 0; i < 32; ++i) cout << names[i] << " = " << r[i] << '\n';
        cout << "Instructions executed: " << steps << '\n';
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
