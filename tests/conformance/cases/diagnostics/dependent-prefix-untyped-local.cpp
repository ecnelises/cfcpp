/* cf-test
purpose = "Marking a dependent template leaves the typename requirement in a block declaration."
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
template<class T> int f() {
  T::template A<int> v{}; // cf-fail
  return v.x;
}
int main() { return f<X>(); }
