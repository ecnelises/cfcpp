/* cf-test
purpose = "Bind a constexpr reference to an existing nonliteral object."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  ~X() {}
};
X y{};
constexpr auto &v = y;
int main() { return v.n; }
