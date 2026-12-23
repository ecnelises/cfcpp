/* cf-test
purpose = "Expose the key comparison as the set value comparison."
clauses = ["set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
int main() {
  std::set<int, std::greater<int>> s{22, 20};
  return s.key_comp()(22, 20) && s.value_comp()(22, 20)
             ? *s.begin() + *s.rbegin()
             : 1;
}
