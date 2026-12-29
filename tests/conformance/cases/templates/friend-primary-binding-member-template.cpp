/* cf-test
purpose = "Deduce a member template parameter from a pointer to another specialization."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  template<class V> F<V> *f(F<V> *p) { return p; }
};
int main() {
  F<int> a;
  return F<char>{}.f(&a) == &a ? 42 : 1;
}
