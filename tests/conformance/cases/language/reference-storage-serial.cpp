/* cf-test
purpose = "Evaluate a repeated default independently and retain both scalar values."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int n;
struct R {
  const int &x = ++n + 0;
};
R a[2] = {{}, {}};
int main() {
  if (n != 2 || &a[0].x == &a[1].x || a[0].x != 1)
    return 2;
  return a[1].x + 40;
}
