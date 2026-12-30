/* cf-test
purpose = "Use the deduced values in constant evaluation and at runtime."
clauses = ["intseq.intseq", "expr.prim.fold"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
template<class T, T... I> constexpr int sum(std::integer_sequence<T, I...>) {
  return (0 + ... + I);
}
static_assert(sum(std::make_integer_sequence<long, 7>{}) == 21);
int main() { return sum(std::make_integer_sequence<unsigned short, 7>{}) * 2; }
