/* cf-test
purpose = "Keep an initializer_list and its elements through a constexpr reference."
clauses = ["dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
constexpr const auto &xs = std::initializer_list<int>{3, 42};
static_assert(xs.size() == 2);
int main() { return xs.begin()[1]; }
