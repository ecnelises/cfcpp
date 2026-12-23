/* cf-test
purpose = "The width of a bit-field is not part of its declared type."
clauses = ["class.bit","dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
struct S {
  unsigned x : 5;
};
decltype(S::x) v;
static_assert(std::is_same_v<decltype(v), unsigned>);
int main() { return 42; }
