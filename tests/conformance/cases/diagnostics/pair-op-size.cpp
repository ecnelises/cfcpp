/* cf-test
purpose = "A three-element array does not model pair-like"
clauses = ["pairs.pair"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
#include <utility>
#include <array>
int main() {
  std::array<int, 3> a{};
  std::pair<int, int> p(a); // cf-fail
}
