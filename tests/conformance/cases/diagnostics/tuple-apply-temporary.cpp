/* cf-test
purpose = "make_from_tuple cannot return a reference bound through a conversion temporary"
clauses = ["tuple.apply"]
mode = "diagnose"
code = "E.static_assert"
years = [23,26]
*/
#include <tuple>
int main() {
  std::tuple<short> t(42);
  const int &r = std::make_from_tuple<const int &>(t); // cf-fail
}
