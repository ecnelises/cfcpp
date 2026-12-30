/* cf-test
purpose = "Expand generated indices into array elements in order."
clauses = ["intseq.intseq", "temp.variadic"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
template<class T, T... I> constexpr int test(std::integer_sequence<T, I...>) {
  int a[]{int(I)...};
  return a[42];
}
static_assert(test(std::make_integer_sequence<char, 43>{}) == 42);
int main() { return test(std::make_index_sequence<43>{}); }
