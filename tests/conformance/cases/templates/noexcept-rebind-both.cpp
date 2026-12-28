/* cf-test
purpose = "Keep the evaluated exception specification of each specialization when its definition arrives."
clauses = ["except.spec", "temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int f(T) noexcept(sizeof(T) > 1);
static_assert(noexcept(f(40)));
static_assert(!noexcept(f(char(2))));
template<class U> int f(U x) noexcept(sizeof(U) > 1) { return int(x); }
static_assert(noexcept(f(1)) && !noexcept(f(char())));
int main() { return f(40) + f(char(2)); }
