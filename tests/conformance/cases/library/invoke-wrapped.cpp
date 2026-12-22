/* cf-test
purpose = "Invocation on a reference wrapper targets the referred object, including a const-qualified wrapper."
clauses = ["func.require","refwrap.helpers"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X { int n; int get() const { return n; } };
int main() {
    X x{40};
    std::invoke(&X::n, std::ref(x)) += 2;
    return std::invoke(&X::get, std::cref(x));
}
