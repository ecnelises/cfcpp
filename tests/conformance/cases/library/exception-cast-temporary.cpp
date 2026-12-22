/* cf-test
purpose = "The deleted overload rejects a temporary owner in a requires expression."
clauses = ["propagation","expr.prim.req"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <exception>
template <class T>
concept Check =
    requires(T t) { std::exception_ptr_cast<int>(static_cast<T &&>(t)); };
static_assert(!Check<std::exception_ptr>);
int main() { return 42; }
