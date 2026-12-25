#include <optional>
#include <stdexcept>
#include <string>
import cfcpp.base;
import cfcpp.ir;
import cfcpp.front;
import cfcpp.backend;
import cfcpp;

namespace {
void expect(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}
} // namespace

int main() {
  using namespace cf;
  expect(valid_utf8("cfcpp-modules"), "base:core UTF-8 check should pass");

  MemoryProject project({{"main.cpp", "template <int... Ns> constexpr int "
                                      "pick() { return Ns...[1]; }\n"
                                      "int main() { return pick<1, 42, 3>(); "
                                      "}\n"}});
  CompileRequest request{project, {"main.cpp"}};
  request.dialect.year = 26;

  front::ModuleGraph graph(request);
  graph.add("main.cpp");
  auto plan = graph.plan();
  expect(plan.size() == 1, "expected a single translation unit");

  front::Context ctx(request);
  graph.translate(ctx, *plan.front(), false, false);
  auto module = front::lower(ctx);
  ir::optimize(module, 2);

  ir::VM vm(module, false);
  auto result = vm.run("main");
  expect(result == 42, "VM execution through cfcpp.front/cfcpp.ir should "
                       "return 42");

  // Emit a native object through cfcpp.backend without headers.
  CompileRequest native_request{project, {"main.cpp"}};
  native_request.dialect.year = 26;
  native_request.target = {Target::ARM64, Target::Darwin};
  front::ModuleGraph native_graph(native_request);
  native_graph.add("main.cpp");
  front::Context native_ctx(native_request);
  native_graph.translate(native_ctx, *native_graph.plan().front(), false,
                         false);
  auto native_module = front::lower(native_ctx);
  ir::optimize(native_module, 2);
  auto image = backend::generate(native_module);
  std::string object = backend::macho(image);
  expect(!object.empty(), "backend object emission should produce bytes");
  return 0;
}
