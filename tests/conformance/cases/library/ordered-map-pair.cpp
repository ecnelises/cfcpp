/* cf-test
purpose = "Deduce a map from iterators over mutable pairs."
clauses = ["map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
int main() {
  std::pair<int, int> p[] = {{1, 42}, {2, 21}};
  std::map m(p, p + 2);
  return m.at(1);
}
