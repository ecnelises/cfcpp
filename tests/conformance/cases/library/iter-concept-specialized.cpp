/* cf-test
purpose = "Obtain the concept tag from a user specialization before a fallback"
clauses = ["iterator.concepts.general","iterator.traits"]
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
namespace std {
template <> struct iterator_traits<Iter> {
  using value_type = int;
  using difference_type = long;
  using iterator_category = input_iterator_tag;
};
} // namespace std
static_assert(std::input_iterator<Iter>);
static_assert(!std::forward_iterator<Iter>);
