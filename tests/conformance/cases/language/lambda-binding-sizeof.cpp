/* cf-test
purpose = "Do not copy a noncopyable object used only in sizeof."
clauses = ["expr.prim.lambda.capture", "expr.sizeof"]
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
  auto f = [=](int x) { return sizeof(n) == sizeof(int) ? x : 0; };
  return f(42);
}
