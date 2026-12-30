/* cf-test
purpose = "Allow an independent arithmetic conversion of a wide integer."
clauses = ["expr.cast", "conv.integral"]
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
  auto v = (int)(Word)p;
  return 42;
}
