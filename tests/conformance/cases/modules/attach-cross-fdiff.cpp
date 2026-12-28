/* cf-test
purpose = "Allow a template overload with a different constraint after import."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fdiff.cppm"]
mode = "run"
result = 42
*/
import attach_cross_fdiff;
template<class U>
  requires(sizeof(U) == 1)
int f(U n) {
  return int(n);
}
int main() { return f(char(42)); }
