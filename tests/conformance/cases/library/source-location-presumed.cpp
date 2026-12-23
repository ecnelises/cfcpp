/* cf-test
purpose = "Distinguish the files and lines of successive invocations."
clauses = ["support.srcloc.cons","cpp.line"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr auto where(L l = L::current()) { return l; }
#line 62 "there.cpp"
constexpr auto outside = where();
#line 42 "here.cpp"
constexpr auto inside = where();
int main() {
  return inside.file_name()[0] == 'h' && outside.file_name()[0] == 't' &&
                 outside.line() == 62
             ? inside.line()
             : 0;
}
