#include <optional>
#include <stdexcept>
#include <string>
import cfcpp;

namespace {
using namespace cf;

void expect(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}
} // namespace

int main() {
  Engine engine;
  MemoryProject valid({{"ok.cpp", "int main() { return 42; }"}});
  auto checked = engine.check({valid, {"ok.cpp"}});
  expect(checked && !checked->rejection, "valid C++23 check should succeed");

  MemoryProject invalid({{"bad.cpp", "int main() { return missing; }"}});
  auto rejected = engine.check({invalid, {"bad.cpp"}});
  expect(rejected && rejected->rejection &&
             rejected->rejection->code == "E.lookup.name",
         "invalid source should return E.lookup.name");

  // Compile and import a semantic-only module purely through `import cfcpp;`.
  MemoryProject iface(
      {{"api.cppm", "export module api;\n"
                    "export int double_it(int n) { return n * 2; }\n"}});
  auto bmi = engine.compile({iface, {"api.cppm"}}, Product::Interface,
                            ModuleOutput::Semantic);
  expect(bmi && !bmi->rejection && !bmi->interface_image.null(),
         "semantic interface compilation should succeed");

  MemoryProject consumer(
      {{"api.cppm", "export module api;\n"
                    "export int double_it(int n) { return n * 2; }\n"},
       {"use.cpp", "import api;\n"
                   "int main() { return double_it(21); }\n"}});
  auto run_mod = engine.run({consumer, {"api.cppm", "use.cpp"}});
  expect(run_mod && run_mod->execution && !run_mod->execution->trap &&
             run_mod->execution->value == 42,
         "module run should return 42");

  // Exercise C++23 explicit object parameter and C++26 pack indexing.
  MemoryProject cpp23(
      {{"this.cpp", "struct Box { int v; int get(this Box self) { return "
                    "self.v; } };\n"
                    "int main() { return Box{42}.get(); }\n"}});
  CompileRequest req23{cpp23, {"this.cpp"}};
  req23.dialect.year = 23;
  auto r23 = engine.run(req23);
  expect(r23 && r23->execution && !r23->execution->trap &&
             r23->execution->value == 42,
         "C++23 run should return 42");

  MemoryProject cpp26(
      {{"pack.cpp", "template<int... Ns> int pick() { return Ns...[1]; }\n"
                    "int main() { return pick<7, 42, 9>(); }\n"}});
  CompileRequest req26{cpp26, {"pack.cpp"}};
  req26.dialect.year = 26;
  auto r26 = engine.run(req26);
  expect(r26 && r26->execution && !r26->execution->trap &&
             r26->execution->value == 42,
         "C++26 run should return 42");

  // Exercise bounded exploration across arguments and union objects.
  MemoryProject args(
      {{"order.cpp", "int f(int a, int b) { return a + b; }\n"
                     "int g(int x) { return x; }\n"
                     "int main() { return f(g(20), g(22)); }\n"}});
  AnalysisOptions arg_opts;
  arg_opts.mode = AnalysisOptions::Mode::Explore;
  arg_opts.model = AnalysisOptions::Model::Arguments;
  arg_opts.max_paths = 4;
  auto arg_report = engine.run({args, {"order.cpp"}}, {}, &arg_opts);
  expect(arg_report && arg_report->analysis &&
             arg_report->analysis->paths.size() == 2,
         "argument exploration should produce two paths");

  MemoryProject obj(
      {{"u.cpp", "union U { int a[2]; };\n"
                 "int main() { U u{}; u.a[0] = 42; return u.a[0]; }\n"}});
  CompileRequest obj_req{obj, {"u.cpp"}};
  obj_req.dialect.year = 26;
  AnalysisOptions obj_opts;
  obj_opts.mode = AnalysisOptions::Mode::Explore;
  obj_opts.model = AnalysisOptions::Model::Objects;
  obj_opts.max_paths = 4;
  auto obj_report = engine.run(obj_req, {}, &obj_opts);
  expect(obj_report && obj_report->analysis &&
             !obj_report->analysis->paths.empty() &&
             obj_report->analysis->paths[0].execution.value == 42,
         "object exploration should succeed");

  // Exercise GuestServices::fixed() and cf::experimental::resolve().
  auto &fixed = GuestServices::fixed();
  expect(fixed.current_zone() == "Etc/UTC", "fixed zone should be Etc/UTC");
  const experimental::Proposal catalog[]{{"P1R0", "first"}, {"P2R0", "second"}};
  auto resolved = experimental::resolve(catalog, {}, "P2R0");
  expect(resolved && resolved->size() == 1 && (*resolved)[0] == "P2R0",
         "proposal resolution should return P2R0");
  auto caps = wire::capabilities();
  expect(!caps.null(), "wire capabilities should be non-null");
  return 0;
}
