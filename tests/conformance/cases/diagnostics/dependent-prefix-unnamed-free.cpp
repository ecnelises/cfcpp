/* cf-test
purpose = "An unmarked dependent qualified name cannot serve as a type in an unqualified namespace function parameter."
clauses = ["temp.res"]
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
template<class T> int f(T::type v) { return v.x; } // cf-fail
int main() { return f<X>({}); }
