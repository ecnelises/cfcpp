/* cf-test
purpose = "The qualifier in a member function parameter still requires a template prefix for a dependent template-id."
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
template<class T> struct O {
  int f(T::R<int>::type v) { return v.x; } // cf-fail
};
int main() { return O<X>{}.f({}); }
