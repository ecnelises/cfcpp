/* cf-test
purpose = "Start the argument list of a function with no named parameters"
clauses = ["cstdarg.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <cstdarg>
int f(...) {
  std::va_list a;
  va_start(a);
  int r = va_arg(a, int);
  va_end(a);
  return r;
}
int main() { return f(42); }
