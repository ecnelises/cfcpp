/* cf-test
purpose = "Handle empty intervals and a destination equal to the excluded endpoint."
clauses = ["list.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> a{20, 22}, b;
  a.splice(a.begin(), b);
  a.splice(a.end(), a, a.begin(), a.end());
  a.splice(a.begin(), b, b.end(), b.end());
  return a.size() == 2 && b.empty() ? a.front() + a.back() : 1;
}
