/* cf-test
purpose = "Deduce a completed global class specialization from a reference parameter."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_deduction.cppm"]
mode = "run"
result = 42
*/
import attach_global_deduction;
template<class U> struct A {
  U v;
};
template<class U> int get(A<U> &v) { return v.v; }
int main() {
  A<int> a{42};
  return get(a);
}
