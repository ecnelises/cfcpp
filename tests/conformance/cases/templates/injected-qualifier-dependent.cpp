/* cf-test
purpose = "Resolve an injected name in a substituted qualifier."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  using Value = T;
  static constexpr T k = 42;
  template<int I> static int f() { return I; }
};
template<class T> int f() { return T::Box::k; }
int main() { return f<Box<int>>(); }
