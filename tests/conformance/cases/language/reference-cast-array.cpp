/* cf-test
purpose = "Round trip an array reference without array decay."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int a[3] = {4, 12, 40};
  using Ref = unsigned (&)[3];
  Ref b = (Ref)a;
  auto &orig = (int (&)[3])b;
  orig[2] += 2;
  return a[2];
}
