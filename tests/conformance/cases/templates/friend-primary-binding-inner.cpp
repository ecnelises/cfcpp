/* cf-test
purpose = "Resolve the other specialization after substituting a member template parameter."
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
  template<class U> int f() { return sizeof(typename F<U>::P) + 38; }
};
int main() { return F<char>{}.f<int>(); }
