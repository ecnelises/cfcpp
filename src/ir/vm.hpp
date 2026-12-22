#pragma once
#include "ir/ir.hpp"
#include <map>

namespace cf::ir {
// Pointers are virtual byte addresses, never host process pointers. Allocation
// IDs are monotonically increasing so a pointer into a dead frame stays stale.
class VM {
    struct Region {
        string bytes, initialized;
        bool writable;
    };
    const Module& mod;
    bool strict;
    Loc loc;
    std::unordered_map<string, const Function*> fns;
    std::unordered_map<string, uint64_t> addresses;
    std::unordered_map<uint64_t, string> indirect;
    std::map<uint64_t, Region> memory;
    uint64_t next = 0x10000;
    uint64_t used = 0;
    [[noreturn]] void error(string message) const;
    uint64_t alloc(size_t n, bool initialized = false, bool writable = true);
    std::pair<Region*, size_t> resolve(uint64_t p, size_t n, bool writing = false);
    uint64_t invoke(const string& name, const vector<uint64_t>& args, int depth);
    uint64_t builtin(const string& name, const vector<uint64_t>& args);

  public:
    explicit VM(const Module& m, bool constexprMode = false);
    uint64_t steps = 0;
    uint64_t limit = 1000000;
    uint64_t memoryLimit = 64ull << 20;
    int depthLimit = 512;
    string output;
    uint64_t run(const string& name, const vector<uint64_t>& args = {});
    uint64_t address(const string& sym) const;
    string read(uint64_t p, size_t n);
    void write(uint64_t p, string_view bytes);
};
} // namespace cf::ir
