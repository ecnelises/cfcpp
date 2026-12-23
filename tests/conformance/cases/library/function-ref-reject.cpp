/* cf-test
purpose = "Assignment from an arbitrary function object is rejected"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct X {
  int operator()() { return 42; }
};
static_assert(!std::is_assignable_v<std::function_ref<int()> &, X &>);
int main() { return 42; }
