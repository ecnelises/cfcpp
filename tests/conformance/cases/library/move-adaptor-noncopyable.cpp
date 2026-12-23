/* cf-test
purpose = "Extract a move-only input iterator from the adaptor"
clauses = ["move.iter.nav","move.iter.op.conv"]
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
using M = std::move_iterator<Input>;
static_assert(std::input_iterator<M>);
int main() {
  int a[] = {0, 42};
  M i{Input(a)};
  i++;
  Input j = std::move(i).base();
  return *j;
}
