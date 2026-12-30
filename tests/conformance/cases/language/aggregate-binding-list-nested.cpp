/* cf-test
purpose = "Read a nested initializer_list within an aggregate member at compile time."
clauses = ["dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct S {
  std::initializer_list<std::initializer_list<int>> items;
};
constexpr S s{{{1, 2}, {3, 42}}};
static_assert(s.items.begin()[1].begin()[1] == 42);
int main() { return s.items.begin()[1].begin()[1]; }
