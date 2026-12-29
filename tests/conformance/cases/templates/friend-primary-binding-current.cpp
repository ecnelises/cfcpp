/* cf-test
purpose = "Use the current specialization when the primary argument is the original parameter."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  using P = T;
  int f() { return sizeof(typename F<T>::P) + 38; }
};
int main() { return F<int>{}.f(); }
