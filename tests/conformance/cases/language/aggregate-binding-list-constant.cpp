/* cf-test
purpose = "Read an initializer_list member in a constant expression."
clauses = ["dcl.init.list", "expr.const"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct A {
  std::initializer_list<int> nums;
};
constexpr A a{{1, 42}};
static_assert(a.nums.begin()[1] == 42);
int main() { return *a.nums.begin() + 41; }
