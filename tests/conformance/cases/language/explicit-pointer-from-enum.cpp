/* cf-test
purpose = "Accept a scoped enumeration as a source of a pointer reinterpretation."
clauses = ["expr.cast", "expr.reinterpret.cast"]
mode = "run"
result = 42
*/
enum class E : unsigned long long { a = 0 };
int f() { return 1; }
int *p = nullptr;
void *g = nullptr;
int n[2];
using Word = unsigned long long;
using Signed = long long;
int main() {
  auto v = (int *)E::a;
  return 42;
}
