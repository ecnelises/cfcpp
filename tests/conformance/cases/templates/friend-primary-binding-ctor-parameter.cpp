/* cf-test
purpose = "Keep the matching primary for an argument in a constructor."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  F<int> *p;
  F(F<int> *q) : p(q) {}
};
int main() {
  F<int> a(nullptr);
  return F<char>{&a}.p == &a ? 42 : 1;
}
