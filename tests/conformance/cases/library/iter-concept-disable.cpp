/* cf-test
purpose = "Honor a qualified specialization that disables subtraction-based distance"
clauses = ["iterator.concept.sizedsentinel","temp.expl.spec"]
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
struct End {
  int *p;
};
bool operator==(Iter i, End s) { return i.p == s.p; }
int operator-(Iter i, End s) { return i.p - s.p; }
int operator-(End s, Iter i) { return s.p - i.p; }
template <>
inline constexpr bool std::disable_sized_sentinel_for<End, Iter> = true;
static_assert(std::sentinel_for<End, Iter>);
static_assert(!std::sized_sentinel_for<End, Iter>);
