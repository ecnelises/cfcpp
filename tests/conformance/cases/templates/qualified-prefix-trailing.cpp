/* cf-test
purpose = "Use a dependent alias template in a trailing return type."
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
template<class T> auto f() -> T::template A<int> { return {}; }
int main() { return f<X>().x; }
