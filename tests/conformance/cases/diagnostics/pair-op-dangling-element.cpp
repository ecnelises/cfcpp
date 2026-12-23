/* cf-test
purpose = "Converting a pair cannot bind a reference through an element temporary"
clauses = ["pairs.pair"]
mode = "diagnose"
code = "E.overload.deleted"
years = [23,26]
*/
#include <utility>
int main() {
  std::pair<short, int> q(1, 2);
  std::pair<const int &, int> p(q); // cf-fail
}
