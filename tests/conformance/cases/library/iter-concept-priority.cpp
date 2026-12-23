/* cf-test
purpose = "Prefer the iterator concept tag over the legacy iterator category"
clauses = ["iterator.concepts.general","iterator.concept.input"]
mode = "constexpr"
*/
#include <iterator>
struct Iter {
  using difference_type = int;
  using value_type = int;
  using iterator_concept = std::input_iterator_tag;
  using iterator_category = std::random_access_iterator_tag;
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
static_assert(std::input_iterator<Iter>);
static_assert(!std::forward_iterator<Iter>);
