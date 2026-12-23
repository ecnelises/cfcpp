/* cf-test
purpose = "Count multiple occurrences of the same key."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_multiset<int> s{1, 1, 2};
  return s.count(1) * 21;
}
