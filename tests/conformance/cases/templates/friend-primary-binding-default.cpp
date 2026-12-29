/* cf-test
purpose = "Use the default introduced by the namespace definition."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class, class> friend struct F;
};
template<class T, class U = T> struct F {
  F<int> *f(F<int> *p) { return p; }
};
int main() {
  F<int> a{};
  return F<char>{}.f(&a) == &a ? 42 : 1;
}
