/* cf-test
purpose = "Allow va_start without parmN only in C++26"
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
  va_start(a); // cf-fail
  va_end(a);
  return n;
}
int main() { return f(42); }
