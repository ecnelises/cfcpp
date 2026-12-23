/* cf-test
purpose = "Selecting a forwarding constructor that would bind to a converted temporary is ill-formed"
clauses = ["pairs.pair"]
mode = "diagnose"
code = "E.overload.deleted"
years = [23,26]
*/
#include <utility>
int main() {
  std::pair<const int &, int> p(short(1), 2); // cf-fail
}
