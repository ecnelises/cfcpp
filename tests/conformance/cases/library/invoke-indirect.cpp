/* cf-test
purpose = "Invocation through a raw or smart pointer dereferences the object before applying either kind of member pointer."
clauses = ["func.require","func.invoke"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <memory>
struct X { int n; int add(int x) { return n + x; } };
int main() {
    auto p = std::make_unique<X>();
    std::invoke(&X::n, p) = 40;
    if (std::invoke(&X::add, p.get(), 2) != 42) return 1;
    std::invoke(&X::n, p.get()) += 1;
    return std::invoke(&X::add, p, 1);
}
