/* cf-test
purpose = "A default argument may inspect an earlier parameter in sizeof"
clauses = ["temp.inst","dcl.fct.default","basic.scope.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T> constexpr int f(T t, int n = sizeof(t)) { return 38 + n; }
static_assert(f(0) == 42);
int main() { return f(0); }
