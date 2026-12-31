/* cf-test
purpose = "A template keyword on the qualifier does not introduce its member as a type in an explicit template argument."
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
template<class U> struct B {
  U v;
};
template<class T> int f() {
  B<T::template R<int>::type> b; // cf-fail
  return b.v.x;
}
int main() { return f<X>(); }
