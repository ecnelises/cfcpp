/* cf-test
purpose = "Form the adjacent specialization from a substituted argument."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<int N> friend struct F;
};
template<int I> struct F {
  F<I + 1> *f(F<I + 1> *p) { return p; }
};
int main() {
  F<3> a{};
  return F<2>{}.f(&a) == &a ? 42 : 1;
}
