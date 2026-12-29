/* cf-test
purpose = "Bind both parameter and result in a static member."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  static F<int> *f(F<int> *p) { return p; }
};
int main() {
  F<int> a{};
  return F<char>::f(&a) == &a ? 42 : 1;
}
