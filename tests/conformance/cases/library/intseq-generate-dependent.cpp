/* cf-test
purpose = "An index sequence formed inside a class template counts the enclosing pack."
clauses = ["intseq.intseq", "intseq.make"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
template<class... T> struct X {
  using List = std::index_sequence_for<T...>;
};
int main() { return 40 + X<char, int>::List::size(); }
