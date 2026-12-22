/* cf-test
purpose = "A member function pointer can be passed directly to optional transform."
clauses = ["optional.monadic","func.require"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
#include <optional>
struct X { int n; int get() const { return n; } };
int main() {
    std::optional<X> x(X{42});
    return x.transform(&X::get).value();
}
