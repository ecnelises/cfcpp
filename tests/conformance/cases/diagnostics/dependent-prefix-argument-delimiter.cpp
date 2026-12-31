/* cf-test
purpose = "A dependent template-id in an explicit argument needs a template disambiguator."
clauses = ["temp.res", "temp.names"]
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
template<class U> struct B {
  U v;
};
template<class T> int f() {
  B<T::A<int>> b; // cf-fail
  return b.v.x;
}
int main() { return f<X>(); }
