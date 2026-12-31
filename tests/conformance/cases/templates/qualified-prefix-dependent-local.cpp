/* cf-test
purpose = "Both explicit keywords can introduce a dependent alias template in a block declaration."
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
template<class T> int f() {
  typename T::template A<int> v{};
  return v.x;
}
int main() { return f<X>(); }
