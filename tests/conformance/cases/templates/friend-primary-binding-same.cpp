/* cf-test
purpose = "A fixed template-id can coincide with the current specialization."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  F<int> *f(F<int> *p) { return p; }
};
int main() {
  F<int> a{};
  return a.f(&a) == &a ? 42 : 1;
}
