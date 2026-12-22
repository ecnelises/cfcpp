#include "front/parser.hpp"
#include "front/pp.hpp"
#include "tools/options.hpp"

namespace cf {
namespace {
// This probe deliberately does not instantiate arbitrary library templates.
// A successful #include says nothing about the completeness of a header.
Json probe(const Options& opt, const string& path, string_view text, bool lower) {
    try {
        auto pp = front::Preprocessor(opt).run(path, text);
        front::Context ctx(opt);
        front::Parser(ctx, pp.parserTokens()).translationUnit();
        if (lower) front::lower(ctx);
        Json result{{"status", "accepted"},
                    {"warnings", std::move(pp.warnings)},
                    {"functions", int(ctx.functions.size())},
                    {"records", int(ctx.records.size())},
                    {"templates", int(ctx.templates.size())}};
        if (!pp.includes.empty()) result["include"] = pp.includes.front().path;
        return result;
    } catch (const Error& ex) {
        return {{"status", "rejected"}, {"diagnostic", ex.json()}};
    }
}

Json headers(const Options& opt, const Json& index) {
    if (index.at("draft").str() != opt.dialect.draft())
        fail("header inventory does not match language draft");
    Json::Array results;
    int missing = 0, rejected = 0, accepted = 0;
    for (auto group : {"cpp", "cxx_wrappers", "c_interop"}) {
        for (auto& name : index.at(group).array()) {
            const string& h = name.str();
            Json info;
            // Test the same search paths, sysroot and dialect gates as a user.
            auto hasInclude = "#if __has_include(<" + h + ">)\n1\n#endif\n";
            auto pp = front::Preprocessor(opt).run("<header-presence>", hasInclude);
            if (pp.parserTokens().empty()) {
                info["status"] = "missing";
                ++missing;
            } else {
                auto include = "#include <" + h + ">\n";
                info = probe(opt, "<isolated-include>", include + include, true);
                if (info.at("status").str() == "accepted")
                    ++accepted;
                else
                    ++rejected;
            }
            info["name"] = name;
            info["category"] = group;
            results.push_back(std::move(info));
        }
    }
    return {{"format", "cfcpp.headers/1"},
            {"draft", opt.dialect.draft()},
            {"target", opt.target.name()},
            {"url", index.at("url")},
            {"sources", index.at("sources")},
            {"method", "isolated double inclusion followed by lowering and IR verification"},
            {"total", int(results.size())},
            {"accepted", accepted},
            {"missing", missing},
            {"rejected", rejected},
            {"headers", std::move(results)}};
}
} // namespace

int audit(const Options& opt) {
    if (opt.action == Action::Headers) {
        if (!opt.inputs.empty()) fail("--headers takes no input files");
        if (opt.resources.empty()) fail("cannot locate drafts.json, use --resource-dir");
        auto index = Json::parse(readFile(opt.resources / "drafts.json"));
        opt.sendJson(opt.dialect.describe(headers(opt, index.at(opt.dialect.base()))));
        return 0;
    }
    if (opt.inputs.empty()) fail("--matrix expects at least one source file");
    vector<Dialect> versions{{20}, {23}, {26}};
    if (opt.dialect.future) versions.push_back(opt.dialect);
    Json::Array sources;
    for (auto& path : opt.inputs) {
        string text = readFile(path);
        Json::Array modes;
        for (auto& dialect : versions) {
            Options opts = opt;
            opts.dialect = dialect;
            Json info = dialect.describe(probe(opts, path, text, false));
            info["draft"] = opts.dialect.draft();
            modes.push_back(std::move(info));
        }
        sources.push_back({{"path", path}, {"modes", std::move(modes)}});
    }
    opt.sendJson({{"format", "cfcpp.matrix/1"},
                  {"target", opt.target.name()},
                  {"method", "front-end acceptance by language mode"},
                  {"sources", std::move(sources)}});
    return 0;
}
} // namespace cf
