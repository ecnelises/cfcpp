#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif
import cfcpp.front;
import cfcpp.ir;
import cfcpp.backend;
import cfcpp.tools;

namespace {
void expect(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}
} // namespace

int main() {
  using namespace cf;
  MemoryProject project(
      {{"main.cpp",
        "template <int... Ns> constexpr int pick() { return Ns...[1]; }\n"
        "int main() { return pick<1, 42, 3>(); }\n"}});
#ifdef _WIN32
  auto name = "cfcpp-native-module-" + std::to_string(::_getpid()) + ".exe";
#else
  auto name = "cfcpp-native-module-" + std::to_string(::getpid());
#endif
  auto exe_path = std::filesystem::temp_directory_path() / name;
  struct Cleanup {
    std::filesystem::path path;
    ~Cleanup() {
      std::error_code ec;
      std::filesystem::remove(path, ec);
    }
  } cleanup{exe_path};

  Options opt(project);
  opt.inputs = {"main.cpp"};
  opt.dialect.year = 26;
  opt.target = Target::host();
  opt.action = Action::Link;
  opt.output = exe_path.string();
  opt.resources = "lib";
  opt.freestanding = true;

  front::ModuleGraph graph(opt);
  graph.add("main.cpp");
  auto units = graph.plan();
  expect(units.size() == 1, "expected a single translation unit");

  front::Context ctx(opt);
  graph.translate(ctx, *units.front(), false, false);
  auto module = front::lower(ctx);
  ir::optimize(module, 2);

  auto linked = emit_native(opt, {std::move(module)});
  expect(linked.has_value() && *linked == 0,
         "emit_native via cfcpp.tools:link should succeed");

  auto run = spawn({exe_path.string()});
  expect(run.has_value() && *run == 42,
         "native executable linked via cfcpp.tools should return 42");
  return 0;
}
