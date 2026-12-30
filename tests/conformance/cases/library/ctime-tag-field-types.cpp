/* cf-test
purpose = "Preserve the declared field types of a timespec across C and C++ names."
clauses = ["ctime.syn", "meta.rel"]
mode = "run"
result = 42
*/
#include <time.h>
#include <ctime>
#include <type_traits>
static_assert(std::is_same_v<decltype(timespec::tv_sec), time_t>);
static_assert(std::is_same_v<decltype(std::timespec::tv_nsec), long>);
int main() { return 42; }
