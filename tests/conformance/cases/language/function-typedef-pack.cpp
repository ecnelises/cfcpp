/* cf-test
purpose = "Expand a parameter pack inside a member typedef."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class... Args> struct S {
  typedef int Predicate(Args...);
};
using Op = S<int>::Predicate;
static_assert(std::is_same_v<Op, int(int)>);
static_assert(std::is_function_v<Op>);
int main() { return 42; }
