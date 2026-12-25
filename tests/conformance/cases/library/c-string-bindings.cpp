/* cf-test
purpose = "Global and std C string functions share the same declarations under the wrapper profile"
clauses = ["headers", "cstring.syn"]
mode = "run"
result = 42
hosted = true
profile = "global-c-names"
*/
#include <cstring>
using namespace std;
int main() {
  const char* p = "42";
  return (::strlen(p) == std::strlen(p) && strlen(p) == 2) ? 42 : 0;
}
