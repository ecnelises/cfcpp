/* cf-test
purpose = "Add a default to the declaration of an imported global class template."
clauses = ["module.unit", "basic.link", "temp.param"]
units = ["units/attach_global_late_default.cppm"]
mode = "run"
result = 42
*/
import attach_global_late_default;
template<class U = int> struct A;
int main() { return A<>{42}.x; }
