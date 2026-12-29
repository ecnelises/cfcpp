/* cf-test
purpose = "Compute a constant argument from the size of the outer parameter."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<int N> friend struct F;
};
template<int T> struct F {
  F<sizeof(T)> *f(F<sizeof(T)> *p) { return p; }
};
int main() {
  F<4> a{};
  return F<1>{}.f(&a) == &a ? 42 : 1;
}
