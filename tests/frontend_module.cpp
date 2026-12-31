#include <optional>
#include <stdexcept>
#include <string>
import cfcpp.front;
import cfcpp;
import cfcpp.tools;

namespace {
void expect(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}
} // namespace

int main() {
  using namespace cf;

  // 1. Preprocessor macro expansion through cfcpp.front:pp.
  MemoryProject pp_project(
      {{"pp.cpp", "#define ANS 42\nint main() { return ANS; }\n"}});
  CompileRequest pp_req{pp_project, {"pp.cpp"}};
  pp_req.dialect.year = 26;
  front::Preprocessor pp(pp_req);
  auto preprocessed = pp.run("pp.cpp");
  expect(preprocessed.text().find("42") != std::string::npos,
         "preprocessor should expand ANS macro to 42");

  // Retain a location after all preprocessing state and source bytes die.
  Loc retained;
  {
    MemoryProject mapped(
        {{"physical.cpp",
          "int first;\n#line 30 \"logical.hpp\"\nint second;\n"
          "#line 70\nint third;\n#line 9 \"\"\nint fourth;\n"}});
    CompileRequest request{mapped, {"physical.cpp"}};
    front::Preprocessor engine(request);
    auto tokens = engine.run("physical.cpp").parser_tokens();
    expect(tokens.size() >= 12 && tokens[0].loc.file == "physical.cpp" &&
               &tokens[0].loc.file.str() == &tokens[1].loc.file.str(),
           "physical token locations should share the input spelling");
    retained = tokens[4].loc;
    expect(retained.file == "logical.hpp" && retained.line == 30 &&
               retained.column == 5 && tokens[7].loc.line == 70 &&
               &tokens[7].loc.file.str() == &retained.file.str() &&
               tokens[10].loc.file.empty() && tokens[10].loc.line == 9,
           "#line should change only the requested parts of the location");
    tokens[4].loc.file = "other.cpp";
  }
  SourceName independent("logical.hpp");
  expect(retained.file == independent && retained.str() == "logical.hpp:30:5" &&
             retained.json().at("file").str() == "logical.hpp",
         "diagnostics must own their paths and compare them by value");

  // The captured environment must remain independent of later bindings.
  front::Template definition;
  auto &scope = definition.environment.emplace_back();
  expect(scope.names.find("T") == scope.names.end() &&
             !scope.has_value("value") && scope.packs.empty(),
         "a new environment should have no local bindings");
  auto &pack = scope.packs["Ts"];
  pack.names.push_back("T0");
  scope.namespace_alias["lib"] = "original";
  auto saved = definition.environment;
  pack.names.push_back("T1");
  scope.namespace_alias["lib"] = "changed";
  scope.vars["value"] = nullptr;
  expect(saved[0].packs.at("Ts").names.size() == 1 &&
             saved[0].namespace_alias.at("lib") == "original" &&
             !saved[0].has_value("value"),
         "mutating an old reference must not modify a captured scope");
  scope = saved[0];
  saved[0].packs["Ts"].names.clear();
  expect(scope.packs.at("Ts").names.size() == 1 && scope.vars.empty(),
         "assignment must replace old tables and own each copied binding");

  // 2. P1689 dependency scanning through cfcpp.front:pp.
  MemoryProject scan_project(
      {{"api.cppm", "export module api;\nexport int val() { return 42; }\n"},
       {"main.cpp", "import api;\nint main() { return val(); }\n"}});
  CompileRequest scan_req{scan_project, {"api.cppm", "main.cpp"}};
  scan_req.dialect.year = 23;
  auto deps = front::scan(scan_req, "p1689");
  expect(!deps.null() && deps.dump().find("api") != std::string::npos,
         "P1689 scan should report module api");

  // 3. Wire protocol execution through cfcpp:protocol.
  Engine engine;
  auto caps = wire::capabilities();
  expect(!caps.null(), "wire capabilities should be non-null JSON");
  std::string request =
      R"({"schema":"cfcpp.request/1","id":"mod","operation":"run","profile":{"edition":"c++26"},"project":{"roots":["m.cpp"],"files":[{"path":"m.cpp","utf8":"template<int... Ns> int pick(){return Ns...[1];} int main(){return pick<1,42,3>();}"}]}})";
  auto raw = wire::submit(engine, request);
  expect(raw.find("completed") != std::string::npos &&
             raw.find("42") != std::string::npos,
         "wire submit should complete with result 42");

  // 4. OS adapters through cfcpp.tools.
  DiskProject disk;
  expect(disk.contains("CMakeLists.txt") || disk.contains("../CMakeLists.txt"),
         "DiskProject should locate CMakeLists.txt");
  SystemServices services;
  expect(services.clock(GuestServices::Clock::Realtime, false).has_value(),
         "SystemServices should provide system clock");
  return 0;
}
