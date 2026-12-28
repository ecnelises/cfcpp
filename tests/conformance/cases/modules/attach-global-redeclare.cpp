/* cf-test
purpose = "Redeclare an imported global class template without losing its definition."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_redeclare.cppm"]
mode = "run"
result = 42
*/
import attach_global_redeclare;
template<class U> struct A;
int main() { return A<int>{42}.n; }
