/* cf-test
purpose = "Accept a deprecated constexpr redeclaration of an ordinary static member."
clauses = ["depr.static.constexpr","class.static.data"]
mode = "run"
result = 42
*/
struct X {
  static constexpr int n = 42;
};
constexpr int X::n;
int main() { return X::n; }
