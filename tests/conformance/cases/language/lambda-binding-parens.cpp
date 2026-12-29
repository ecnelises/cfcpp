/* cf-test
purpose = "Hide a local with a parenthesized parameter name."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct NoCopy {
  int value = 40;
  NoCopy() = default;
  NoCopy(const NoCopy &) = delete;
};
int main() {
  NoCopy n;
  auto f = [=](int(n)) { return n; };
  return f(42);
}
