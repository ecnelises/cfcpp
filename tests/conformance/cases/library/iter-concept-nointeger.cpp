/* cf-test
purpose = "Exclude integer-like sentinels in the C++26 sentinel concept"
clauses = ["iterator.concept.sentinel"]
mode = "constexpr"
years = [26]
*/
#include <iterator>
struct Iter {
  using difference_type = int;
  using value_type = int;
  int *p;
  int &operator*() const { return *p; }
  Iter &operator++() {
    ++p;
    return *this;
  }
  Iter operator++(int) {
    auto t = *this;
    ++*this;
    return t;
  }
  bool operator==(const Iter &) const = default;
};
bool operator==(int, Iter);
static_assert(!std::sentinel_for<int, Iter>);
