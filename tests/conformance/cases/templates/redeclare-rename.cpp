/* cf-test
purpose = "Constant evaluation sees a definition with renamed template and function parameters."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T> constexpr T id(T x);
template <typename X> constexpr X id(X y) { return y; }
static_assert(id(42) == 42);
int main() { return id(42); }
