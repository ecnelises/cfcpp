/* cf-test
purpose = "Require both subtraction expressions to return exactly the difference type"
clauses = ["iterator.concept.sizedsentinel"]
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
long operator-(Iter a, Iter b) { return a.p - b.p; }
static_assert(!std::sized_sentinel_for<Iter, Iter>);
static_assert(std::sentinel_for<Iter, Iter>);
