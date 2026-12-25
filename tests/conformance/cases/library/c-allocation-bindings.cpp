/* cf-test
purpose = "The allocation and number conversion wrapper declarations can be used unqualified or via std"
clauses = ["headers", "c.malloc"]
mode = "run"
result = 42
hosted = true
profile = "global-c-names"
*/
#include <cstdlib>
using namespace std;
int main() {
  char* p = static_cast<char*>(malloc(3));
  if (!p) return 1;
  p[0] = '4'; p[1] = '2'; p[2] = 0;
  auto n = ::strtol(p, nullptr, 10);
  std::free(p);
  return n;
}
