/* cf-test
purpose = "An explicit typename introduces a nested non-template type in a block declaration."
clauses = ["temp.res"]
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
  typename T::type v{};
  return v.x;
}
int main() { return f<X>(); }
