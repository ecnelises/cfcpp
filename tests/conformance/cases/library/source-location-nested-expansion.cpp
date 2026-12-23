/* cf-test
purpose = "Preserve the presumed location through macro rescanning."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
#define HERE() std::source_location::current()
#define LINE() HERE().line()
int main() {
#line 42
  return LINE();
}
