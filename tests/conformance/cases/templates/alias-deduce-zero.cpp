/* cf-test
purpose = "An empty integer pack is deduced through index_sequence"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
template <std::size_t... I> int f(std::index_sequence<I...>) {
  return sizeof...(I) + 42;
}
int main() { return f(std::index_sequence<>{}); }
