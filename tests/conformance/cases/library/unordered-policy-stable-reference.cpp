/* cf-test
purpose = "Preserve the address of a mapped element through rehash."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
int main() {
  std::unordered_map<int, int> m{{1, 42}};
  int *p = &m.at(1);
  m.rehash(100);
  return p == &m.at(1) ? *p : 1;
}
