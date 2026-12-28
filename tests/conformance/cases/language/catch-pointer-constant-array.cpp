/* cf-test
purpose = "Adding qualifications to a class pointer keeps the original array extent."
clauses = ["except.handle", "conv.qual", "expr.add", "expr.const"]
years = [26]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
};
constexpr int probe() {
  B a[2]{};
  try {
    throw a;
  } catch (const B *p) {
    return p[1].n;
  }
  return 0;
}
static_assert(probe() == 42);
int main() { return probe(); }
