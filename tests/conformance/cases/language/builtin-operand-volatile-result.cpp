/* cf-test
purpose = "Keep volatile on the prefix lvalue and remove it from the postfix prvalue."
clauses = ["over.built", "expr.post.incr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct C {
  operator volatile int &();
};
static_assert(std::is_same_v<decltype(C {} ++), int>);
static_assert(std::is_same_v<decltype(++C{}), volatile int &>);
int main() { return 42; }
