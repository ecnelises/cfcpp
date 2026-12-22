#pragma once
#include "base/base.hpp"
#include <optional>

namespace cf {
enum class Action {
    Link,
    Object,
    Assembly,
    Tokens,
    Preprocess,
    Check,
    Matrix,
    Headers,
    Scan,
    EmitIR,
    EmitAST,
    Optimize,
    Analyze,
    Verify,
    Vm,
    Codegen,
    Targets,
    Proposals,
    Version,
    Help
};
struct Options {
    string tool;
    Action action = Action::Link;
    vector<string> inputs;
    string output;
    bool json = false, pretty = false, verbose = false, freestanding = false, nostdinc = false;
    bool targetSet = false, stdSet = false, nostdlib = false;
    int level = 0;
    string entry;
    vector<uint64_t> arguments;
    vector<string> programArguments;
    std::optional<string> vmInput, vmInputFile, programName;
    uint64_t vmSteps = 1000000, vmMemory = 64ull << 20;
    int vmDepth = 512;
    vector<fs::path> include;
    vector<std::pair<char, string>> defines;
    fs::path resources, sysroot;
    vector<string> link;
    string linker;
    string scanFormat = "p1689";
    Target target = Target::host();
    Dialect dialect;
    void parse(int argc, char** argv);
    void send(string_view data) const;
    void sendJson(const Json& v) const;
};
int audit(const Options& opt);
int compile(const Options& opt);
int run(const Options& opt);
} // namespace cf
