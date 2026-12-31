/* cf-test
purpose = "A type argument may explicitly disambiguate both its dependent type and class template qualifier."
clauses = ["temp.res", "temp.dep.type"]
mode = "run"
result = 42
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
  B<typename T::template R<int>::type> b;
  return b.v.x;
}
int main() { return f<X>(); }
