/* cf-test
purpose = "Both subtraction directions independently require the iterator difference type, even if the other result converts to it."
clauses = ["iterator.concept.sizedsentinel"]
mode = "constexpr"
*/
#include <cstddef>
#include <iterator>

template<class L, class R> struct Stop {
  const int *p;
  friend bool operator==(int *i, Stop s) { return i == s.p; }
  friend L operator-(int *i, Stop s) { return i - s.p; }
  friend R operator-(Stop s, int *i) { return s.p - i; }
};
using D = std::ptrdiff_t;
static_assert(std::sized_sentinel_for<Stop<D, D>, int *>);
static_assert(!std::sized_sentinel_for<Stop<unsigned, D>, int *>);
static_assert(!std::sized_sentinel_for<Stop<D, unsigned>, int *>);
