/* cf-test
purpose = "Adapt input iterators without adapting non-iterator sentinels"
clauses = ["const.iterators.alias","const.iterators.ops"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
struct End {
  int *p;
  friend bool operator==(int *i, End e) { return i == e.p; }
};
static_assert(std::same_as<std::const_sentinel<End>, End>);
int main() {
  int a[] = {21, 21};
  auto i = std::make_const_iterator(a);
  auto s = std::make_const_sentinel(End{a + 2});
  int n = 0;
  while (i != s)
    n += *i++;
  return n;
}
