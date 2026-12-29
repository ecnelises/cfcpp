/* cf-test
purpose = "The class key selects the correct friend despite a global object."
clauses = ["basic.lookup.elab", "class.friend"]
mode = "run"
result = 42
*/
struct M {
  static int f();
};
int M;
class X {
  friend struct M;
  static constexpr int k = 42;
};
int M::f() { return X::k; }
int main() { return M::f(); }
