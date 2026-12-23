/* cf-test
purpose = "Insert a transferred map node after equivalent multimap elements."
clauses = ["container.node.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> x{{3, 20}};
  std::multimap<int, int> y{{3, 22}};
  auto i = y.insert(x.extract(3));
  return x.empty() ? i->second + y.begin()->second : 0;
}
