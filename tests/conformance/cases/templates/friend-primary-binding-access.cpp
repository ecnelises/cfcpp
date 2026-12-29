/* cf-test
purpose = "Retain the grant while resolving a pointer through an alias."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  using Y = F<int>;
  static int f(Y *) { return A::ok; }
};
int main() {
  F<int> a;
  return F<char>::f(&a);
}
