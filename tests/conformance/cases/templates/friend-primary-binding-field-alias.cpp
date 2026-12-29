/* cf-test
purpose = "Resolve the fixed field specialization through a member alias."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  using I = F<int>;
  I *p;
};
int main() {
  F<int> a{};
  F<char> b{&a};
  return b.p == &a ? 42 : 1;
}
