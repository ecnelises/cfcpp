/* cf-test
purpose = "A field bound cannot query the alias of an incomplete specialization."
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
  int a[sizeof(typename F<int>::P)]; // cf-fail
};
int main() { return sizeof(F<char>) / sizeof(int) + 38; }
