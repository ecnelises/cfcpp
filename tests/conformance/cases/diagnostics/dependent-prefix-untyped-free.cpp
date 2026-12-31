/* cf-test
purpose = "Marking a dependent template leaves the typename requirement in an unqualified namespace function parameter."
clauses = ["temp.res", "temp.names"]
mode = "diagnose"
code = "E.template.typename"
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
template<class T> int f(T::template A<int> v) { return v.x; } // cf-fail
int main() { return f<X>({}); }
