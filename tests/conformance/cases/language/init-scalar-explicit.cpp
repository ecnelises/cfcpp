/* cf-test
purpose = "Scalar direct-initialization selects explicit conversion functions with the requested result."
clauses = ["over.match.conv", "dcl.init", "dcl.init.list"]
mode = "run"
result = 42
*/
struct Value {
  explicit constexpr operator int() const { return 20; }
  explicit constexpr operator bool() const { return true; }
};
int main() {
  Value x;
  int first(x);
  int second{x};
  bool a(x);
  bool b{x};
  return first + second + int(a) + int(b);
}
