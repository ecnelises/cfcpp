/* cf-test
purpose = "Gate assignment through a const proxy by the selected edition."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
template <class T>
concept Writable = requires(const T &x) { x = true; };
static_assert(Writable<std::vector<bool>::reference> ==
              (__cplusplus >= 202302L));
int main() { return 42; }
