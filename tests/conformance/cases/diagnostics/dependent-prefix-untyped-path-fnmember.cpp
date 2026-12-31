/* cf-test
purpose = "A template keyword on the qualifier does not introduce its member as a type in a member function body."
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
template<class T> struct O {
  int f() {
    T::template R<int>::type v{}; // cf-fail
    return v.x;
  }
};
int main() { return O<X>{}.f(); }
