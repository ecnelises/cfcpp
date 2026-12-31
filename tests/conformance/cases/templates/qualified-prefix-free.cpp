/* cf-test
purpose = "A namespace function parameter can use a fully disambiguated dependent type."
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
template<class T> int f(typename T::template A<int> v) { return v.x; }
int main() { return f<X>({}); }
