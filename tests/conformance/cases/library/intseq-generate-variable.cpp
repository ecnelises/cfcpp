/* cf-test
purpose = "A variable template can query a nested dependent sequence size."
clauses = ["intseq.intseq", "intseq.make"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
template<typename T> struct R {
  using seq = std::make_integer_sequence<T, 4>;
};
template<class T> constexpr int value = R<T>::seq::size();
int main() { return value<int> + 38; }
