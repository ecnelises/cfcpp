/* cf-test
purpose = "Postincrement a single-pass input iterator without copying a previous value"
clauses = ["move.iter.nav","move.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct Input {
  using difference_type = std::ptrdiff_t;
  using value_type = int;
  using iterator_concept = std::input_iterator_tag;
  int *p;
  int &operator*() const { return *p; }
  Input &operator++() {
    ++p;
    return *this;
  }
  void operator++(int) { ++p; }
};
using M = std::move_iterator<Input>;
static_assert(std::input_iterator<M>);
static_assert(!std::forward_iterator<M>);
static_assert(std::same_as<decltype(std::declval<M &>()++), void>);
int main() {
  int a[] = {0, 42};
  M i(Input{a});
  i++;
  return *i;
}
