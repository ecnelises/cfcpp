/* cf-test
purpose = "Legacy iterator detection infers the forward category"
clauses = ["iterator.traits","forward.iterators"]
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
static_assert(std::is_same_v<std::iterator_traits<Iter>::iterator_category,
                             std::forward_iterator_tag>);
