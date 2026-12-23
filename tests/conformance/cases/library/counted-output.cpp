/* cf-test
purpose = "Use a counted output iterator whose const form is not dereferenceable"
clauses = ["counted.iter.elem","counted.iter.nav"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct Output {
  using difference_type = std::ptrdiff_t;
  int *p;
  Output &operator*() { return *this; }
  Output &operator++() {
    ++p;
    return *this;
  }
  Output operator++(int) {
    Output old = *this;
    ++p;
    return old;
  }
  Output &operator=(int n) {
    *p = n;
    return *this;
  }
};
using C = std::counted_iterator<Output>;
static_assert(std::output_iterator<C, int>);
static_assert(!std::input_iterator<C>);
int main() {
  int a[2]{};
  C i(Output{a}, 2);
  *i++ = 20;
  *i++ = 22;
  return i == std::default_sentinel ? a[0] + a[1] : 0;
}
