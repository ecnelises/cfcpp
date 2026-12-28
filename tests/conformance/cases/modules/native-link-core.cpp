/* cf-test
purpose = "Resolve a global object and a const method through independent named module imports."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_core.cppm"]
mode = "run"
result = 42
*/
import interop.core;
int main() {
  wire::Item p{10};
  if (p.value(3) != 30 || wire::result != 2)
    return 1;
  return wire::use(&p, 4);
}
