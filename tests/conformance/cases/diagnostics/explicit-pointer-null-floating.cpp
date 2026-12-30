/* cf-test
purpose = "The type of nullptr cannot be cast to double."
clauses = ["expr.reinterpret.cast", "expr.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
enum class E : unsigned long long { a = 0 };
int f() { return 1; }
int *p = nullptr;
void *g = nullptr;
int n[2];
using Word = unsigned long long;
using Signed = long long;
int main() {
  auto v = (double)nullptr; // cf-fail
  return 42;
}
