/* cf-test
purpose = "The qualifier in a new-type-id still requires a template prefix for a dependent template-id."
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
template<class T> int f() {
  auto p = new T::R<int>::type; // cf-fail
  int v = p->x;
  delete p;
  return v;
}
int main() { return f<X>(); }
