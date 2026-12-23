/* cf-test
purpose = "Erase all equivalents using a key reference into the same group."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_multiset<int> s{1, 1, 42};
  auto &x = *s.find(1);
  if (s.erase(x) != 2)
    return 1;
  return *s.begin();
}
