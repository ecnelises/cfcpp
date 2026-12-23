/* cf-test
purpose = "Save an input value for postincrement and retain prvalues in an arrow proxy"
clauses = ["common.iter.nav","common.iter.access"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct Value {
  int n;
};
struct Input {
  using value_type = Value;
  using difference_type = std::ptrdiff_t;
  using iterator_concept = std::input_iterator_tag;
  int *p{};
  Value operator*() const { return {*p}; }
  Input &operator++() {
    ++p;
    return *this;
  }
  void operator++(int) { ++p; }
};
struct Last {
  int *p;
  friend bool operator==(Input i, Last s) { return i.p == s.p; }
};
using It = std::common_iterator<Input, Last>;
int main() {
  int a[] = {42, 0};
  It i(Input{a});
  auto r = i++;
  return i->n == 0 ? (*r).n : 0;
}
