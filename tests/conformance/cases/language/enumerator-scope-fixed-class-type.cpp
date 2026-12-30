/* cf-test
purpose = "Preserve a short underlying type through qualified member lookup."
clauses = ["dcl.enum", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Q {
  enum E : short {
    A = 40,
    B = Q::A + (std::is_same_v<decltype(Q::A), short> ? 2 : 1)
  };
};
static_assert(std::is_same_v<decltype(Q::A), Q::E>);
int main() { return Q::B; }
