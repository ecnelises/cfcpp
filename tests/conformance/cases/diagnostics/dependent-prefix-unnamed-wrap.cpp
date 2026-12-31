/* cf-test
purpose = "An unmarked dependent qualified name cannot serve as a type in an explicit template argument."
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
template<class U> struct B {
  U v;
};
template<class T> int f() {
  B<T::type> b; // cf-fail
  return b.v.x;
}
int main() { return f<X>(); }
