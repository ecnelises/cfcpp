/* cf-test
purpose = "Exclude prvalue proxy assignments that fail the const reference expressions"
clauses = ["iterator.concept.writable"]
mode = "constexpr"
*/
#include <iterator>
struct Proxy {
  void operator=(int);
};
struct Iter {
  Proxy operator*() const;
};
static_assert(!std::indirectly_writable<Iter, int>);
