/* cf-test
purpose = "Permit an initially incomplete recursive value type."
clauses = ["list.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
struct Node {
  std::list<Node> children;
  int n = 0;
};
int main() {
  Node n;
  n.children.emplace_back().n = 42;
  return n.children.front().n;
}
