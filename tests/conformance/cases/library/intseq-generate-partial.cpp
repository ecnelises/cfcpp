/* cf-test
purpose = "Match generated sequence types in a class template partial specialization."
clauses = ["intseq.intseq", "temp.class"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
template<class I> struct X;
template<class T, T... I> struct X<std::integer_sequence<T, I...>> {
  static constexpr int value = (0 + ... + I);
};
int main() { return X<std::make_index_sequence<7>>::value * 2; }
