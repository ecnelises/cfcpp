/* cf-test
purpose = "A pointer to another specialization need not complete its pointee."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  F<T *> *p;
};
int main() {
  F<int *> a{};
  F<int> b{&a};
  return b.p == &a ? 42 : 1;
}
