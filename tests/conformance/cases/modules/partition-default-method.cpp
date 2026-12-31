/* cf-test
purpose = "Complete a member declared in a partition and add a default on its definition."
clauses = ["module.import", "dcl.fct.default", "class.mfct"]
mode = "run"
result = 42
units = ["units/part_defaults_method_core.cppm","units/part_defaults_method.cppm"]
*/
import part_defaults_method;

int main() {
  Counter c;
  return c.read();
}
