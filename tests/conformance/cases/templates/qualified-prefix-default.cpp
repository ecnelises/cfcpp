/* cf-test
purpose = "Supply a disambiguated class member template as the default type argument."
clauses = ["temp.res", "temp.names"]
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
template<class T, class P = T::template A<int>> struct B {
  P v;
};
int main() { return B<X>{}.v.x; }
