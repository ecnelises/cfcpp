/* cf-test
purpose = "Retain the fixed specialization named by a pointer field."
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
};
int main() {
  F<int> a{};
  F<char> b{&a};
  return b.p == &a ? 42 : 1;
}
