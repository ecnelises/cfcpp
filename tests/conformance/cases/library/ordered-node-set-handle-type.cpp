/* cf-test
purpose = "Share node type across compatible unique and equivalent-key sets."
clauses = ["container.node.overview","container.node.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
#include <type_traits>
using H = std::set<int>::node_type;
static_assert(
    std::is_same_v<H, std::multiset<int, std::greater<int>>::node_type>);
static_assert(!std::is_copy_constructible_v<H>);
static_assert(std::is_nothrow_move_constructible_v<H>);
int main() {
  H h;
  return h.empty() && !h ? 42 : 0;
}
