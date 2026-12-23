/* cf-test
purpose = "Take a function template address and evaluate the specialization in a constant expression."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> constexpr T value() { return T(42); }
constexpr int (*fn)() = value;
static_assert(fn() == 42);
int main() { return fn(); }
