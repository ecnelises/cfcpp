#include "front/pp.hpp"
#include <algorithm>
#include <set>

namespace cf::front {
namespace {
struct Scan {
    const Options& opt;
    bool full;
    Json::Array rules;
    void unit(string path, string object) {
        auto pp = Preprocessor(opt).run(path);
        auto ts = pp.parserTokens();
        Json::Array supplies, needs, files, edges;
        std::set<string> seen, imports;
        files.emplace_back(path);
        seen.insert(path);
        for (auto& f : pp.includes) {
            if (seen.insert(f.path).second) files.emplace_back(f.path);
            edges.push_back({{"from", f.from},
                             {"to", f.path},
                             {"location", f.loc.json()},
                             {"system", f.system},
                             {"embedded", f.embedded}});
        }
        string primary;
        auto require = [&](string name, string lookup, Loc loc, bool reexport) {
            if (!imports.insert(name).second) return;
            Json req{{"logical-name", name}};
            if (!lookup.empty()) {
                req["lookup-method"] = lookup;
                req["unique-on-source-path"] = true;
                vector<fs::path> dirs = opt.include;
                if (lookup == "include-quote")
                    dirs.insert(dirs.begin(), fs::path(loc.file).parent_path());
                if (!opt.nostdinc) dirs.push_back(opt.resources / "c++/include");
                for (auto& dir : dirs) {
                    auto file = dir / name.substr(1, name.size() - 2);
                    if (fs::is_regular_file(file)) {
                        req["source-path"] = file.lexically_normal().string();
                        break;
                    }
                }
            }
            if (full) {
                req["location"] = loc.json();
                req["reexport"] = reexport;
            }
            needs.push_back(std::move(req));
        };
        int depth = 0;
        bool start = true;
        auto is = [&](size_t i, string_view word) { return i < ts.size() && ts[i].is(word); };
        for (size_t i = 0; i < ts.size(); ++i) {
            if (is(i, "{")) {
                ++depth;
                start = false;
                continue;
            }
            if (is(i, "}")) {
                --depth;
                start = true;
                continue;
            }
            if (depth) continue;
            if (is(i, ";")) {
                start = true;
                continue;
            }
            if (!start) continue;
            start = false;
            size_t k = i;
            bool exported = is(k, "export");
            k += exported;
            bool mod = is(k, "module");
            if (!mod && !is(k, "import")) continue;
            Loc loc = ts[k++].loc;
            if (k >= ts.size() || is(k, ";") || (is(k, ":") && is(k + 1, "private"))) continue;
            string name, lookup;
            if (!mod && ts[k].kind == Kind::String) {
                name = ts[k++].text;
                lookup = "include-quote";
            } else if (!mod && is(k, "<")) {
                lookup = "include-angle";
                while (k < ts.size() && !is(k, ">"))
                    name += ts[k++].text;
                if (k == ts.size()) fail(loc, "unterminated header import", "E.scan");
                name += ts[k++].text;
            } else {
                if (is(k, ":") && !mod) {
                    if (primary.empty())
                        fail(loc, "partition import without a module declaration", "E.scan");
                    name = primary + ":";
                    ++k;
                }
                if (k >= ts.size() || !ts[k].id()) continue;
                name += ts[k++].text;
                while (k + 1 < ts.size() && (is(k, ".") || is(k, ":")) && ts[k + 1].id()) {
                    name += ts[k++].text;
                    name += ts[k++].text;
                }
            }
            if (!is(k, ";") && !is(k, "[")) continue;
            if (mod) {
                primary = name.substr(0, name.find(':'));
                if (exported || name.contains(':')) {
                    Json info{
                        {"logical-name", name}, {"is-interface", exported}, {"source-path", path}};
                    if (full) info["location"] = loc.json();
                    supplies.push_back(std::move(info));
                } else
                    require(name, "", loc, false);
            } else
                require(name, lookup, loc, exported);
            i = k - 1;
        }
        Json rule{{"primary-output", object}};
        if (!supplies.empty()) rule["provides"] = std::move(supplies);
        if (!needs.empty()) rule["requires"] = std::move(needs);
        if (full) {
            rule["source"] = path;
            rule["files"] = std::move(files);
            rule["includes"] = std::move(edges);
            rule["target"] = opt.target.name();
            rule = opt.dialect.describe(std::move(rule));
        }
        rules.push_back(std::move(rule));
    }
};
} // namespace
Json scan(const Options& opt) {
    if (opt.scanFormat != "p1689" && opt.scanFormat != "full")
        fail("dependency format must be p1689 or full");
    Scan context{opt, opt.scanFormat == "full"};
    if (opt.inputs.empty()) fail("dependency scan needs at least one source");
    for (auto& path : opt.inputs) {
        auto name = fs::path(path).filename();
        name.replace_extension(opt.target.arch == Target::VM      ? ".cfvm"
                               : opt.target.os == Target::Windows ? ".obj"
                                                                  : ".o");
        context.unit(path, name.string());
    }
    Json report{{"version", 1}, {"revision", 0}, {"rules", std::move(context.rules)}};
    if (context.full) report["format"] = "cfcpp.deps/1";
    return report;
}
} // namespace cf::front
