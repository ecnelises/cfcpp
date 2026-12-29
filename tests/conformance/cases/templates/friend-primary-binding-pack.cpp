/* cf-test
purpose = "Expand the empty class pack independently of a two-element specialization."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class...> friend struct F;
};
template<class... Ts> struct F {
  F<int, char> *f(F<int, char> *p) { return p; }
};
int main() {
  F<int, char> a{};
  return F<>{}.f(&a) == &a ? 42 : 1;
}
