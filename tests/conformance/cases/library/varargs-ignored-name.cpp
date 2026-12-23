/* cf-test
purpose = "Discard every trailing va_start operand in C++26"
clauses = ["cstdarg.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <cstdarg>
int f(int k, int n, ...) {
  std::va_list a;
  va_start(a, k);
  va_end(a);
  return n;
}
int main() { return f(0, 42); }
