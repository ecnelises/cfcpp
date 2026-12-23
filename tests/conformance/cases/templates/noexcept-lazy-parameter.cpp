/* cf-test
purpose = "Resolve a parameter name from the context of a delayed exception expression."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f(T t) noexcept(sizeof(t) == 1) { return t; }
static_assert(noexcept(f('a')));
static_assert(!noexcept(f(1)));
int main() { return f(42); }
