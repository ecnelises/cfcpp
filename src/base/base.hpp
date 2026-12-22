#pragma once
#include "base/json.hpp"
#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cf {
namespace fs = std::filesystem;
using std::string;
using std::string_view;
using std::to_string;
using std::vector;
struct Loc {
    string file;
    int line = 0;
    int column = 0;
    Json json() const;
    string str() const;
    explicit operator bool() const { return !file.empty(); }
};

struct Error : std::runtime_error {
    Loc loc;
    string code;
    vector<std::pair<Loc, string>> notes;
    Error(Loc loc, string message, string code)
        : std::runtime_error(std::move(message)), loc(std::move(loc)), code(std::move(code)) {}
    Json json() const;
};
[[noreturn]] inline void fail(Loc loc, string message, string code = "E.frontend") {
    throw Error(std::move(loc), std::move(message), std::move(code));
}
[[noreturn]] inline void fail(string message) {
    fail({}, std::move(message), "E.driver");
}
string readFile(const fs::path& path);
void writeFile(const fs::path& path, string_view data);
int spawn(const vector<string>& args, bool verbose = false);
string hexBytes(string_view bytes);
string unhex(string_view text);
uint64_t alignUp(uint64_t value, uint64_t align);
struct Target {
    enum Arch { X64, ARM64, RV64, VM } arch;
    enum OS { Linux, Darwin, Windows, Virtual } os;
    string name() const;
    string symbol(string_view s) const;
    string format() const;
    int longSize() const { return os == Windows ? 4 : 8; }
    static Target parse(string name);
    static Target host();
    bool operator==(const Target&) const = default;
};
inline constexpr Target targets[] = {
    {Target::X64, Target::Linux},   {Target::ARM64, Target::Linux},
    {Target::RV64, Target::Linux},  {Target::ARM64, Target::Darwin},
    {Target::X64, Target::Windows}, {Target::ARM64, Target::Windows},
    {Target::VM, Target::Virtual}};
struct Dialect {
    int year = 23;
    bool future = false;
    vector<string> proposals;
    int macro() const { return year == 20 ? 202002 : year == 23 ? 202302 : 202603; }
    string draft() const { return year == 20 ? "n4861" : year == 23 ? "n4950" : "n5050"; }
    string base() const { return "c++" + to_string(year); }
    string name() const { return future ? "future" : base(); }
    bool operator==(const Dialect&) const = default;
    static Dialect parse(string_view name);
    static Dialect fromIR(const Json& module);
    static Json available();
    void enable(string paper);
    bool enabled(string_view paper) const;
    Json describe(Json info) const;
};
} // namespace cf
