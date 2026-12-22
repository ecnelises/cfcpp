/* cf-test
purpose = "A compound requirement tests both the exception specification and the expression type."
clauses = ["expr.prim.req","expr.unary.noexcept"]
mode = "constexpr"
*/
#include <concepts>
template<class T> concept Readable = requires(const T& t) {
    { t.read() } noexcept -> std::same_as<int>;
};
struct Good { int read() const noexcept; };
struct Throws { int read() const; };
struct Other { double read() const noexcept; };
static_assert(Readable<Good> && !Readable<Throws> && !Readable<Other>);
