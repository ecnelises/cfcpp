/* cf-test
purpose = "Count values removed by nonmember erase_if."
clauses = ["set.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{1, 20, 11, 22};
  auto n = std::erase_if(s, [](int x) { return x < 20; });
  return n == 2 ? *s.begin() + *s.rbegin() : 1;
}
