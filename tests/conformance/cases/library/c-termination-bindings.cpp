/* cf-test
purpose = "The C termination functions in cstdlib are visible globally without ambiguity when std is imported"
clauses = ["headers", "cstdlib.syn"]
mode = "run"
result = 42
hosted = true
profile = "global-c-names"
*/
#include <cstdlib>
using namespace std;
static_assert(requires {
  ::abort(); ::exit(1); ::_Exit(1); ::quick_exit(1); ::atexit(nullptr);
  abort(); exit(1); _Exit(1); quick_exit(1); atexit(nullptr);
  ::at_quick_exit(nullptr); at_quick_exit(nullptr);
});
static_assert(noexcept(std::atexit(nullptr)));
static_assert(noexcept(std::at_quick_exit(nullptr)));
int main() { return 42; }
