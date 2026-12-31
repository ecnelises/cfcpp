/* cf-test
purpose = "A lambda parameter may name a dependent member template with the template prefix."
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
template<class T> int f() {
  return [](T::template A<int> v) { return v.x; }({});
}
int main() { return f<X>(); }
