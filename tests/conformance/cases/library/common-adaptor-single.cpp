/* cf-test
purpose = "Compare only against the sentinel when the input type lacks self-comparison"
clauses = ["common.iter.cmp","common.iter.access"]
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
  It j(Input{a + 1});
  It last(Last{a + 2});
  return i == j && i != last && last != j ? i->n : 0;
}
