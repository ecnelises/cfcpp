/* cf-test
purpose = "Assign duplicate elements through an initializer list."
clauses = ["multiset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::multiset<int> s{2, 3};
  s = {21, 21};
  return s.count(21) * 21;
}
