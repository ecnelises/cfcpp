/* cf-test
purpose = "Use an alias naming another specialization in two positions."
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
  Y *f(Y *p) { return p; }
};
int main() {
  F<int> a;
  return F<char>{}.f(&a) == &a ? 42 : 1;
}
