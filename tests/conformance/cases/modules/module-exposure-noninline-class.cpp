/* cf-test
purpose = "Allow TU-local helpers in ordinary in-class members, out-of-class definitions and friends attached to a named module."
clauses = ["basic.link", "module.interface", "dcl.inline", "class.friend"]
mode = "run"
result = 42
units = ["units/expose_noninline_class.cppm"]
*/
import expose_noninline_class;
int main() {
  Account a(8);
  if (a.read() != 10 || inspect(a) != 10) return 1;
  return a.update(32);
}
