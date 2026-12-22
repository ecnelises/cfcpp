/* cf-test
purpose = "A stored exception created outside a handler can be propagated with its original type."
clauses = ["propagation"]
mode = "run"
result = 42
*/
#include <exception>
int main() {
    if (std::current_exception()) return 1;
    auto e = std::make_exception_ptr(42);
    try { std::rethrow_exception(e); }
    catch (int value) { return value; }
    return 2;
}
