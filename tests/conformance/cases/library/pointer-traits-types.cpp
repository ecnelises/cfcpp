/* cf-test
purpose = "An explicitly supplied element type, rebind alias and difference type take priority. Raw and inferred pointer specializations retain their associated types."
clauses = ["pointer.traits.types","pointer.traits.functions","meta.rel"]
mode = "constexpr"
*/
#include <memory>
#include <type_traits>
struct Tagged {
    using element_type = long;
    using difference_type = int;
    template<class U> using rebind = U*;
};
template<class T, class Tag> struct Ptr { T* raw; };
using P = std::pointer_traits<Tagged>;
using Q = std::pointer_traits<Ptr<int, short>>;
static_assert(std::is_same_v<P::difference_type, int>);
static_assert(std::is_same_v<P::element_type, long>);
static_assert(std::is_same_v<P::rebind<char>, char*>);
static_assert(std::is_same_v<Q::element_type, int>);
static_assert(std::is_same_v<Q::rebind<long>, Ptr<long, short>>);
static_assert(std::is_same_v<std::pointer_traits<void*>::element_type, void>);
constexpr bool test() {
    int n = 3;
    return std::pointer_traits<int*>::pointer_to(n) == &n;
}
static_assert(test());
