/* cf-test
purpose = "Use C++26 member iterators and the corresponding const iterator aliases."
clauses = ["valarray.range", "template.valarray"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <iterator>
#include <type_traits>
#include <valarray>
using namespace std;
int main() {
  valarray<int> a{3, 4, 5};
  const auto &c = a;
  static_assert(is_same_v<decltype(a.begin()), valarray<int>::iterator>);
  static_assert(is_same_v<decltype(c.end()), valarray<int>::const_iterator>);
  if (c.end() - c.begin() != 3 || std::begin(a) != a.begin())
    return 1;
  *a.begin() = 33;
  return c.sum();
}
