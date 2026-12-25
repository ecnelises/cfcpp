#include <cstdint>
#include <filesystem>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>
import cfcpp.front;
import cfcpp;
import cfcpp.tools;

namespace {
using namespace cf;

struct Case {
  std::vector<std::string> inputs;
  int year;
  int result;
  std::string output;
};

void expect(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}

Json observe(const Project &project, const Case &test) {
  CompileRequest request{project, test.inputs};
  request.resources = "lib";
  request.module_paths = {"."};
  request.dialect.year = test.year;
  auto report = require_input(Engine{}.run(request));
  expect(!report.rejection.has_value(), "unexpected compile rejection");
  auto &run = report.execution.value();
  expect(!run.trap.has_value(), "unexpected runtime trap");
  expect(run.value == uint64_t(test.result) && run.output == test.output &&
             run.errors.empty(),
         "unexpected execution result or output");
  return request.dialect.describe({{"result", int64_t(*run.value)},
                                   {"stdout", run.output},
                                   {"stderr", run.errors},
                                   {"steps", int64_t(run.steps)}});
}
} // namespace

int main() {
  DiskProject disk;
  MemoryProject::Files files;
  for (auto root : {"examples", "lib"}) {
    for (auto &entry : fs::recursive_directory_iterator(root)) {
      if (entry.is_regular_file())
        files.emplace(entry.path().lexically_normal().string(),
                      require_input(disk.read(entry)));
    }
  }
  MemoryProject memory(std::move(files));

  const Case fixtures[] = {
      {{"examples/sum.cpp"}, 23, 45, ""},
      {{"examples/records.cpp"}, 23, 0, "1 lime\n3 apple\n3 olive\n"},
      {{"examples/modules/main.cpp", "examples/modules/area.cpp",
        "examples/modules/geometry.cppm", "examples/modules/point.cppm"},
       23,
       0,
       "Twice the area is 42\n"},
  };
  for (auto &test : fixtures) {
    auto expected = observe(disk, test);
    auto actual = observe(memory, test);
    expect(expected.dump() == actual.dump(),
           "DiskProject and MemoryProject results differ");
  }

  // Exercise cfcpp.front:odr and CompileRequest::export_definitions.
  MemoryProject odr_project(
      {{"inline_fn.cpp", "inline int answer() { return 42; }\nint main() { "
                         "return answer(); }\n"}});
  CompileRequest req{odr_project, {"inline_fn.cpp"}};
  req.dialect.year = 23;
  req.export_definitions = true;
  auto compiled = require_input(Engine{}.compile(req, Product::Check));
  expect(!compiled.rejection.has_value(),
         "inline_fn.cpp should compile cleanly");
  expect(!compiled.definition_image.null(),
         "export_definitions should populate definition_image");

  front::DefinitionIndex index;
  expect(!index.image(req).null(),
         "DefinitionIndex::image should return non-null JSON");
  return 0;
}
