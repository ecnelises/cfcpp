/* cf-test
purpose = "Preserve repeated elements during list deduction."
clauses = ["unord.multiset.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_multiset s{21, 21};
  return s.count(21) * 21;
}
