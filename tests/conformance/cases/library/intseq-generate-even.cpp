/* cf-test
purpose = "A fold can select a subset of generated values."
clauses = ["intseq.intseq", "expr.prim.fold"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
template<class T, T... I> constexpr int even(std::integer_sequence<T, I...>) {
  return (0 + ... + (I % 2 == 0 ? I : 0));
}
int main() { return even(std::make_index_sequence<13>{}); }
