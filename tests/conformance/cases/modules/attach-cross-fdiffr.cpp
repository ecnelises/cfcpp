/* cf-test
purpose = "Distinguish function template signatures with different return types."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fdiffr.cppm"]
mode = "run"
result = 42
*/
import attach_cross_fdiffr;
template<class U> long f(U);
int main() {
  int (*selected)(int) = &f<int>;
  return selected(42);
}
