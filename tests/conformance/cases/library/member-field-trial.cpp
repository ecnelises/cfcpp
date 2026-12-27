/* cf-test
purpose = "A trial constant evaluation with an uninitialized subobject must not determine the result of dynamic initialization."
clauses = ["expr.const", "basic.start.static", "meta.const.eval"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
struct S { int x; };
struct Box {
  int S::*p;
  int value;
  constexpr Box() : value(std::is_constant_evaluated() ? 1 : 42) {}
};
Box obj;
int main() { return obj.value; }
