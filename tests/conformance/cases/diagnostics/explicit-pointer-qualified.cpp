/* cf-test
purpose = "Reject a pointer conversion to a cv-qualified narrow integer."
clauses = ["expr.cast", "expr.reinterpret.cast"]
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
  auto v = (volatile int)p; // cf-fail
  return 42;
}
