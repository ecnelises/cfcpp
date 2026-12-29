/* cf-test
purpose = "Keep the primary when a fixed argument occupies a constant slot."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<int N> friend struct F;
};
template<int I> struct F {
  F<1> *f(F<1> *p) { return p; }
};
int main() {
  F<1> a{};
  return F<2>{}.f(&a) == &a ? 42 : 1;
}
