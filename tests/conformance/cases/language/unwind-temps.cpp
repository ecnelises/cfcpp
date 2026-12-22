/* cf-test
purpose = "Earlier temporaries are destroyed exactly once after a full-expression cleanup fails."
clauses = ["except.ctor"]
mode = "run"
result = 42
hosted = false
*/
int n;
struct T {
  int i;
  ~T() noexcept(false) {
    n = 10 * n + i;
    if (i == 2)
      throw 42;
  }
};
int main() {
  try {
    (T{1}, T{2}, T{3});
  } catch (int x) {
    return n == 321 ? x : n;
  }
  return 1;
}
