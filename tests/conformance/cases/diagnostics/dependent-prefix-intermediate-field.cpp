/* cf-test
purpose = "The qualifier in a non-static data member still requires a template prefix for a dependent template-id."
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
template<class T> struct Box {
  T::R<int>::type v; // cf-fail
};
int main() { return Box<X>{}.v.x; }
