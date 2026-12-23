/* cf-test
purpose = "Return a pointer to a const element from arrow and to_address"
clauses = ["const.iterators.ops"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
struct Node {
  int v;
};
int main() {
  Node a[] = {{42}};
  auto i = std::make_const_iterator(a);
  static_assert(std::same_as<decltype(i.operator->()), const Node *>);
  return std::to_address(i) == a ? i->v : 0;
}
