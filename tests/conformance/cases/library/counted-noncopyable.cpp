/* cf-test
purpose = "Extract a noncopyable input iterator following a single-pass postincrement"
clauses = ["counted.iter.access","counted.iter.nav"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
struct Input {
  using difference_type = std::ptrdiff_t;
  using value_type = int;
  using iterator_concept = std::input_iterator_tag;
  int *p;
  explicit Input(int *q) : p(q) {}
  Input(const Input &) = delete;
  Input(Input &&) = default;
  Input &operator=(Input &&) = default;
  int &operator*() const { return *p; }
  Input &operator++() {
    ++p;
    return *this;
  }
  void operator++(int) { ++p; }
};
using M = std::counted_iterator<Input>;
static_assert(std::input_iterator<M>);
int main() {
  int a[] = {0, 42};
  M i{Input(a), 2};
  i++;
  Input j = std::move(i).base();
  return *j;
}
