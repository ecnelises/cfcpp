/* cf-test
purpose = "Merge a multiset into a set without duplicates."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_multiset<int> s{20, 22};
  std::unordered_set<int> t;
  t.merge(s);
  return *t.find(20) + *t.find(22);
}
