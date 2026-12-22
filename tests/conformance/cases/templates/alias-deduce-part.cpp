/* cf-test
purpose = "A partial specialization can deduce an integer pack through a standard alias"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
template <class T> struct Seq {
  static constexpr int value = 0;
};
template <std::size_t... I> struct Seq<std::index_sequence<I...>> {
  static constexpr int value = (I + ...);
};
int main() { return Seq<std::index_sequence<2, 40>>::value; }
