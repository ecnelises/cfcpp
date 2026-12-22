/* cf-test
purpose = "Ambiguous initialization and a deleted exact match are both excluded by expression-based construction queries."
clauses = ["over.match.best","meta.unary.prop","meta.rel"]
mode = "constexpr"
*/
#include <type_traits>
struct Ambiguous {
    Ambiguous(long);
    Ambiguous(unsigned);
};
struct Deleted {
    Deleted(int) = delete;
    Deleted(double);
};
static_assert(!std::is_constructible_v<Ambiguous, int>);
static_assert(!std::is_convertible_v<int, Ambiguous>);
static_assert(!std::is_constructible_v<Deleted, int>);
static_assert(!std::is_convertible_v<int, Deleted>);
static_assert(std::is_convertible_v<double, Deleted>);
