/* cf-test
purpose = "The decltype of an unparenthesized binding names its referenced type."
clauses = ["dcl.struct.bind","dcl.type.decltype"]
mode = "constexpr"
*/
#include <type_traits>
struct Pair { int first; long second; };
constexpr int f() {
    Pair pair{19, 23};
    const auto& [x, y] = pair;
    static_assert(std::is_same_v<decltype(x), const int>);
    static_assert(std::is_same_v<decltype((y)), const long&>);
    return x + y;
}
static_assert(f() == 42);
