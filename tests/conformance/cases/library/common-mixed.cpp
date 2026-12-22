/* cf-test
purpose = "A derived rvalue and const base lvalue have a const lvalue common reference"
clauses = ["meta.trans.other","dcl.init.ref"]
mode = "constexpr"
*/
#include <type_traits>
struct B {};
struct D : B {};
static_assert(
    std::is_same_v<std::common_reference_t<D &&, const B &>, const B &>);
