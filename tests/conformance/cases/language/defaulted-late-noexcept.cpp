/* cf-test
purpose = "A user-provided defaulted constructor retains its potentially throwing specification."
clauses = ["dcl.fct.def.default", "except.spec"]
mode = "run"
result = 42
*/
struct Late { Late(); };
Late::Late() = default;
struct First { First() = default; };
struct Fixed { Fixed() noexcept; };
Fixed::Fixed() noexcept = default;
static_assert(!noexcept(Late{}));
static_assert(noexcept(First{}));
static_assert(noexcept(Fixed{}));
int main() { return 42; }
