/* cf-test
purpose = "Delay a parameter default that queries a different specialization."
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
  static int f(int k = sizeof(typename F<int>::P)) { return k + 38; }
};
int main() { return F<char>::f(); }
