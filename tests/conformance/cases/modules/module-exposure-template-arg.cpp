/* cf-test
purpose = "Permit instantiating exported module templates with the importer's own TU-local types and reading usable constants in the template's module"
clauses = ["basic.link", "module.interface"]
mode = "run"
result = 42
units = ["units/expose_template_ok.cppm"]
*/
import expose_template_ok;
namespace {
struct Local {
  int v;
};
} // namespace
int main() {
  Local a = id(Local{32});
  Box<Local> b{a};
  return from_sk() == 10 ? add_const(b.value.v) : 1;
}
