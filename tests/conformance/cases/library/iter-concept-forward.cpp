/* cf-test
purpose = "Classify an increment-only iterator with a regular equality relation"
clauses = ["iterator.concept.forward","iterator.concept.bidir"]
mode = "constexpr"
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
static_assert(std::forward_iterator<Iter>);
static_assert(!std::bidirectional_iterator<Iter>);
