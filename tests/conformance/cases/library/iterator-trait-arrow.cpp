/* cf-test
purpose = "Inferred iterator traits use the result type of a member arrow operator"
clauses = ["iterator.traits"]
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
  int *operator->() const { return p; }
  bool operator==(const Iter &) const = default;
};
static_assert(std::is_same_v<std::iterator_traits<Iter>::pointer, int *>);
