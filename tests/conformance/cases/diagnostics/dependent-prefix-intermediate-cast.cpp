/* cf-test
purpose = "The qualifier in a static_cast target still requires a template prefix for a dependent template-id."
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
template<class T> int f() { return static_cast<T::R<int>::type>(Val{}).x; } // cf-fail
int main() { return f<X>(); }
