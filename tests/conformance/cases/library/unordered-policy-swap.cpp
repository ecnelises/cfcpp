/* cf-test
purpose = "Follow an iterator through an exchange of two hash tables."
clauses = ["unord.req","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
#include <utility>
int main() {
  std::unordered_set<int> a{20}, b{22};
  auto i = a.begin();
  std::swap(a, b);
  return i == b.begin() ? *i + *a.begin() : 1;
}
