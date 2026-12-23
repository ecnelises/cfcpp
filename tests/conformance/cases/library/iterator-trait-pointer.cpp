/* cf-test
purpose = "Object pointers retain cv in reference and pointer types and expose a contiguous concept"
clauses = ["iterator.traits"]
mode = "constexpr"
*/
#include <iterator>
using Tr = std::iterator_traits<const volatile int *>;
static_assert(
    std::is_same_v<Tr::iterator_category, std::random_access_iterator_tag>);
static_assert(
    std::is_same_v<Tr::iterator_concept, std::contiguous_iterator_tag>);
static_assert(std::is_same_v<Tr::value_type, int> &&
              std::is_same_v<Tr::reference, const volatile int &> &&
              std::is_same_v<Tr::pointer, const volatile int *>);
