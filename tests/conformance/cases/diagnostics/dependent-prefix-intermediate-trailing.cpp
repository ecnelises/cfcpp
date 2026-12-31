/* cf-test
purpose = "The qualifier in a trailing return type still requires a template prefix for a dependent template-id."
clauses = ["temp.names", "temp.dep.type"]
mode = "diagnose"
code = "E.template.prefix"
*/
struct Val {
  int x = 42;
};
struct X {
  using type = Val;
  template<class T> struct R : Val {
    using type = Val;
  };
  template<class T> using A = Val;
};
template<class T> auto f() -> T::R<int>::type { return {}; } // cf-fail
int main() { return f<X>().x; }
