// Load the same fixtures via disk and a closed memory project. The disk
// adapter is explicitly linked only in this test, never in the archive.
#include "engine/engine.hpp"
#include "tools/files.hpp"
#include <iostream>

namespace {
using namespace cf;
struct Case {
  vector<string> inputs;
  int year;
  int result;
  string output, diagnostic;
};

Json observe(const Project &project, const Case &test) {
  CompileRequest request{project, test.inputs};
  request.resources = "lib";
  request.module_paths = {"."};
  request.include = {"inc"};
  request.dialect.year = test.year;
  LifetimeTrace trace;
  if (test.inputs.front() == "examples/range-lifetime.cpp")
    request.lifetime = &trace;
  auto report = require_input(Engine{}.run(request));
  if (report.rejection) {
    if (report.rejection->code != test.diagnostic)
      throw *report.rejection;
    return report.rejection->json();
  }
  auto &run = report.execution.value();
  if (run.trap) {
    if (run.trap->code != test.diagnostic)
      throw *run.trap;
    return run.trap->json();
  }
  if (!test.diagnostic.empty() || run.value != uint64_t(test.result) ||
      run.output != test.output || !run.errors.empty())
    fail("unexpected execution of " + test.inputs.front());
  auto result = request.dialect.describe({{"result", int64_t(*run.value)},
                                          {"stdout", run.output},
                                          {"stderr", run.errors},
                                          {"steps", int64_t(run.steps)}});
  if (request.lifetime)
    result["lifetime"] = trace.json(request.dialect);
  return result;
}
} // namespace

int main() {
  using namespace cf;
  DiskProject disk;
  MemoryProject::Files files;
  for (auto &path : fs::recursive_directory_iterator("."))
    if (path.is_regular_file())
      files.emplace(path.path().lexically_normal().string(),
                    require_input(disk.read(path)));
  MemoryProject memory(std::move(files));
  const Case fixtures[] = {
      {{"examples/sum.cpp"}, 23, 45},
      {{"examples/records.cpp"}, 23, 0, "1 lime\n3 apple\n3 olive\n"},
      {{"examples/modules/main.cpp", "examples/modules/area.cpp",
        "examples/modules/geometry.cppm", "examples/modules/point.cppm"},
       23,
       0,
       "Twice the area is 42\n"},
      {{"include.cpp"}, 23, 42},
      {{"header.cpp"}, 23, 42},
      {{"binary.cpp"}, 26, 42},
      {{"unicode.cpp"}, 23, 42},
      {{"missing.cpp"}, 23, 0, "", "E.cpp"},
      {{"macro.cpp"}, 23, 0, "", "E.parse"},
      {{"client.cpp"}, 23, 42},
      {{"client.cpp"}, 20, 0, "", "E.module.dialect"},
      {{"examples/range-lifetime.cpp"}, 20, 1},
      {{"examples/range-lifetime.cpp"}, 23, 0},
      {{"examples/range-lifetime.cpp"}, 26, 0},
      {{"old.cpp"}, 20, 42},
      {{"order.cpp"}, 23, 42},
      {{"order.cpp"}, 26, 42},
      {{"fold.cpp"}, 20, 0, "", "E.overload.ambiguous"},
      {{"fold.cpp"}, 23, 0, "", "E.overload.ambiguous"},
      {{"fold.cpp"}, 26, 42},
      {{"auto.cpp"}, 23, 0, "", "E.vm.ub.uninitialized"},
      {{"auto.cpp"}, 26, 0, "", "E.vm.erroneous.uninitialized"},
      {{"common.cpp"}, 23, 42},
      {{"constant.cpp"}, 23, 0, "", "E.constexpr"},
      {{"union.cpp"}, 23, 0, "", "E.vm.ub.uninitialized"},
      {{"union.cpp"}, 26, 0, "", "E.vm.ub.lifetime"},
  };
  for (auto &test : fixtures) {
    auto expected = observe(disk, test);
    auto actual = observe(memory, test);
    if (expected.dump() != actual.dump())
      fail("provider mismatch for " + test.inputs.front());
    Json row{{"roots", Json::Array(test.inputs.begin(), test.inputs.end())},
             {"standard", "c++" + to_string(test.year)},
             {"expected", std::move(actual)}};
    std::cout << row.dump() << '\n';
  }
}
