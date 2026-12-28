/* cf-test
purpose = "Complete a global class template declared in an imported linkage specification."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_class.cppm"]
mode = "run"
result = 42
*/
import attach_global_class;
template<class U> struct A {
  U n;
};
int main() { return A<int>{42}.n; }
