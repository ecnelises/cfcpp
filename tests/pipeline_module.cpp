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

  // Exercise cfcpp.ir:analysis symbols exported through cfcpp.ir.
  CreationSet set{1, 0, 1, "byte", true, CreationSet::Kind::Allocation};
  expect(set.advance() && set.mask == 0 && !set.advance(),
         "ir:analysis CreationSet binary advance should visit 1 -> 0");
  ir::ChoicePlan plan;
  expect(plan.sites.empty(), "ir:analysis ChoicePlan should start empty");

  MemoryProject project({{"main.cpp", "template <int... Ns> constexpr int "
                                      "pick() { return Ns...[1]; }\n"
                                      "int main() { return pick<1, 42, 3>(); "
                                      "}\n"}});
  CompileRequest request{project, {"main.cpp"}};
  request.dialect.year = 26;

  front::ModuleGraph graph(request);
  graph.add("main.cpp");
  auto units = graph.plan();
  expect(units.size() == 1, "expected a single translation unit");

  front::Context ctx(request);
  graph.translate(ctx, *units.front(), false, false);
  auto module = front::lower(ctx);
  ir::optimize(module, 2);

  ir::VM vm(module, false);
  auto result = vm.run("main");
  expect(result == 42, "VM execution through cfcpp.front/cfcpp.ir should "
                       "return 42");

  // Capture a semantic module interface through cfcpp.front:modules.
  MemoryProject iface({{"api.cppm", "export module api;\n"
                                    "export struct Seq { int a = 10; int b = "
                                    "a + 32; };\n"}});
  CompileRequest iface_request{iface, {"api.cppm"}};
  iface_request.dialect.year = 26;
  front::ModuleGraph iface_graph(iface_request);
  iface_graph.add("api.cppm");
  auto iface_units = iface_graph.plan();
  front::Context iface_ctx(iface_request);
  iface_graph.translate(iface_ctx, *iface_units.front(), true, true);
  auto image = iface_graph.image(*iface_units.front(), false);
  expect(!image.null(), "front:modules semantic capture should produce JSON");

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
  auto obj_image = backend::generate(native_module);
  std::string object = backend::macho(obj_image);
  expect(!object.empty(), "backend object emission should produce bytes");
  return 0;
}
