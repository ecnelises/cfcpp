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
