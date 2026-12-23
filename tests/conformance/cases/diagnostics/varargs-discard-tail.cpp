/* cf-test
purpose = "Discard trailing preprocessing arguments to va_start only in C++26"
clauses = ["cstdarg.syn","cpp.replace"]
mode = "diagnose"
[cxx20]
code = "E.cpp.macro"
[cxx23]
code = "E.cpp.macro"
[cxx26]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, unknown, not_even_defined); // cf-fail
  va_end(a);
  return n;
}
int main() { return f(42); }
