/* cf-test
purpose = "The default exchange operation has the exception specification of its selected moves."
clauses = ["meta.unary.prop","utility.swap","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
struct X { X(X&&) noexcept(false); X& operator=(X&&) noexcept; };
static_assert(std::is_swappable_v<X> && !std::is_nothrow_swappable_v<X>);
int main(){return 42;}
