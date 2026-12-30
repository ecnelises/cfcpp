/* cf-test
purpose = "Deduce sequence values after forwarding a dependent integral type and length."
clauses = ["intseq.intseq", "intseq.make", "temp.alias"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
template<class T, T N> using Make = std::make_integer_sequence<T, N>;
template<class T, T... I> int sum(std::integer_sequence<T, I...>) {
  return (0 + ... + I);
}
int main() { return sum(Make<long, 7>{}) * 2; }
