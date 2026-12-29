/* cf-test
purpose = "Resolve a nested class member body in the enclosing specialization."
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
  struct N {
    int f() { return sizeof(typename F<int>::P) + 38; }
  };
};
int main() { return F<char>::N{}.f(); }
