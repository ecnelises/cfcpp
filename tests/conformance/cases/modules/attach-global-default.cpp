/* cf-test
purpose = "Inherit a template argument default from an imported global declaration."
clauses = ["module.unit", "basic.link", "temp.param"]
units = ["units/attach_global_default.cppm"]
mode = "run"
result = 42
*/
import attach_global_default;
template<class U> struct A {
  U x;
};
int main() { return A<>{42}.x; }
