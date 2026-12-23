/* cf-test
purpose = "Require an eligible dereference type for the rvalue reference alias"
clauses = ["iterator.cust.move","iterator.synopsis"]
mode = "constexpr"
*/
#include <iterator>
template <class T>
concept Valid = requires { typename std::iter_rvalue_reference_t<T>; };
static_assert(!Valid<int>);
static_assert(!Valid<void *>);
struct X {
  void operator*() const {}
};
static_assert(!Valid<X>);
int main() { return 42; }
