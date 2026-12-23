/* cf-test
purpose = "Apply integral promotion to a small unscoped enumeration"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
enum E : unsigned char { answer = 42 };
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int v = va_arg(a, int);
  va_end(a);
  return v;
}
int main() { return f(1, answer); }
