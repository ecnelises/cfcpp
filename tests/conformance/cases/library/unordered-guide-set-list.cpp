/* cf-test
purpose = "Deduce keys from an initializer list and keep unique elements."
clauses = ["unord.set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_set s{22, 20, 20};
  return s.size() == 2 ? *s.find(20) + *s.find(22) : 1;
}
