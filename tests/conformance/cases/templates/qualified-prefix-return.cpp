/* cf-test
purpose = "Declare a namespace function template returning a dependent alias specialization."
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
template<class T> T::template A<int> f() { return {}; }
int main() { return f<X>().x; }
