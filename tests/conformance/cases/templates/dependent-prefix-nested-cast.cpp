/* cf-test
purpose = "A marked qualifier leaves a terminal dependent type name in a static_cast target."
clauses = ["temp.names", "temp.dep.type"]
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
template<class T> int f() {
  return static_cast<T::template R<int>::type>(Val{}).x;
}
int main() { return f<X>(); }
