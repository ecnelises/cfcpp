/* cf-test
purpose = "Use the difference and value types from a partial specialization even after completion."
clauses = ["iterator.traits", "incrementable.traits", "readable.traits"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>

template <class T> struct Cursor {
  using difference_type = short;
  using value_type = int;
};
namespace std {
template <class T>
struct iterator_traits<Cursor<T *>> : iterator_traits<T *> {};
} // namespace std
using It = Cursor<long *>;
static_assert(std::same_as<std::iter_value_t<It>, long>);
static_assert(sizeof(std::iterator_traits<It>) != 0);
static_assert(std::same_as<std::iter_difference_t<const It &>, std::ptrdiff_t>);
static_assert(std::same_as<std::iter_difference_t<Cursor<int>>, short>);
static_assert(std::same_as<std::iter_value_t<Cursor<int>>, int>);

int main() { return 42; }
