/* cf-test
purpose = "Retain the source node that duplicates a key in the destination map."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::multimap<int, int> s{{1, 22}, {2, 21}};
  std::map<int, int> d{{1, 20}};
  d.merge(s);
  return s.size() == 1 && d.size() == 2 ? d.at(1) + s.begin()->second : 0;
}
