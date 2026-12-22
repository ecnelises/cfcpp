/* cf-test
purpose = "An rvalue wrapper can yield an existing lvalue reference without binding a reference optional to a temporary."
clauses = ["optional.ref.ctor","refwrap.access","meta.unary.prop"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
#include <optional>
int main() {
    int n = 40;
    std::optional<int&> value(std::ref(n));
    *value += 2;
    return n;
}
