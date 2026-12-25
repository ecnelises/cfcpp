#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>
import cfcpp.front;
import cfcpp.ir;
import cfcpp;

namespace {
void expect(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}
} // namespace

int main() {
  using namespace cf;

  // 1. Direct Preprocessor -> Parser -> lower -> optimize -> VM via modules
  // using C++26 reflection (^^ and [: ... :]), inspecting ReflectionStore.
  MemoryProject refl_project({{"refl.cpp", "struct Pair { int a; int b; };\n"
                                           "int main() {\n"
                                           "  constexpr auto ty = ^^Pair;\n"
                                           "  typename[:ty:] p{20, 22};\n"
                                           "  return p.a + p.b;\n"
                                           "}\n"}});
  CompileRequest refl_req{refl_project, {"refl.cpp"}};
  refl_req.dialect.year = 26;
  front::Preprocessor pp(refl_req);
  auto tokens = pp.run("refl.cpp");
  front::Context ctx(refl_req);
  front::Parser parser(ctx, tokens.parser_tokens());
  parser.translation_unit();
  auto &store = front::reflections(ctx);
  expect(store.active && !store.entries.empty(),
         "cfcpp.front:reflection should expose active ReflectionStore");
  auto module = front::lower(ctx);
  ir::optimize(module, 2);
  ir::VM vm(module, false);
  expect(vm.run("main") == 42,
         "direct cfcpp.front:parser pipeline should return 42");

  // 2. C++26 std::meta::define_aggregate through Engine::run.
  MemoryProject::Files meta_files;
  for (auto &entry :
       std::filesystem::recursive_directory_iterator("lib/c++/include")) {
    if (!entry.is_regular_file())
      continue;
    std::ifstream in(entry.path(), std::ios::binary);
    std::string content((std::istreambuf_iterator<char>(in)),
                        std::istreambuf_iterator<char>());
    meta_files.emplace(entry.path().lexically_normal().string(),
                       std::move(content));
  }
  meta_files.emplace(
      "meta.cpp",
      "#include <meta>\n"
      "struct Target;\n"
      "consteval {\n"
      "  std::meta::define_aggregate(^^Target, "
      "{std::meta::data_member_spec(^^int, {.name = \"value\"})});\n"
      "}\n"
      "int main() { Target t{42}; return t.value; }\n");
  MemoryProject meta_project(std::move(meta_files));
  CompileRequest meta_req{meta_project, {"meta.cpp"}};
  meta_req.resources = "lib";
  meta_req.dialect.year = 26;
  auto report = require_input(Engine{}.run(meta_req));
  expect(!report.rejection.has_value(),
         "define_aggregate fixture should compile cleanly");
  auto &run = report.execution.value();
  expect(!run.trap.has_value() && run.value == uint64_t(42),
         "define_aggregate fixture should return 42");
  return 0;
}
