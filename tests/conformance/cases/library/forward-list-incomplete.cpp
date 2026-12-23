/* cf-test
purpose = "Permit an initially incomplete recursive forward list value type."
clauses = ["forward.list.overview"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.overview"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
struct Node {
  std::forward_list<Node> children;
  int n = 0;
};
int main() {
  Node n;
  n.children.emplace_front().n = 42;
  return n.children.front().n;
}
