/* cf-test
purpose = "The any_cast pointer overload set preserves constness and never throws"
clauses = ["any.nonmembers"]
mode = "constexpr"
*/
#include <any>
using namespace std;
static_assert(is_same_v<decltype(any_cast<int>(declval<any *>())), int *>);
static_assert(
    is_same_v<decltype(any_cast<int>(declval<const any *>())), const int *>);
static_assert(noexcept(any_cast<int>(declval<any *>())));
static_assert(!noexcept(any_cast<int>(declval<any &>())));
