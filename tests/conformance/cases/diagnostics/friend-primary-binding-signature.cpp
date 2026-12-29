/* cf-test
purpose = "Reject immediate lookup in an incomplete different specialization."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.incomplete"
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  using P = T;
  typename F<int>::P f() { return 42; } // cf-fail
};
int main() { return F<char>{}.f(); }
