/* cf-test
purpose = "Substitute a nested type reached via the injected class name."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  using Value = T;
  static constexpr T k = 42;
  template<int I> static int f() { return I; }
};
template<class T> int f() {
  typename T::Box::Value v = 42;
  return v;
}
int main() { return f<Box<int>>(); }
