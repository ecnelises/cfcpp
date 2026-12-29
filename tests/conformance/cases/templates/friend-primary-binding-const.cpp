/* cf-test
purpose = "Retain the pointee qualification on both sides of a member signature."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  const F<int> *f(const F<int> *p) const { return p; }
};
int main() {
  F<int> a{};
  return F<long>{}.f(&a) == &a ? 42 : 1;
}
