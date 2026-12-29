/* cf-test
purpose = "Hide an uncopyable outer variable with an array parameter."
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
  auto f = [=](int n[2]) { return n[0] + n[1]; };
  int a[]{40, 2};
  return f(a);
}
