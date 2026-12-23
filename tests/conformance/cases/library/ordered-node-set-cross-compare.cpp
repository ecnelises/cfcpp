/* cf-test
purpose = "Transfer a detached node between sets ordered differently."
clauses = ["container.node.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
int main() {
  std::set<int, std::greater<int>> src{42, 12};
  std::set<int> dst;
  auto x = dst.insert(src.extract(src.begin()));
  return x.inserted ? *x.position : 1;
}
