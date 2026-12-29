/* cf-test
purpose = "Avoid an extra capture when an inner parameter hides a local."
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
  auto f = [=](int x) { return [](int n) { return n; }(x); };
  return f(42);
}
