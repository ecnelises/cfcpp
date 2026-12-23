/* cf-test
purpose = "Compare sets independent of insertion order."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_set<int> s{20, 22}, t{22, 20};
  return t == s ? 42 : 1;
}
