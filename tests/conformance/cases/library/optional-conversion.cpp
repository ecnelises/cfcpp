/* cf-test
purpose = "Conversions between optional types preserve absence and distinguish a nested disengaged optional from outer absence."
clauses = ["optional.ctor","optional.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
int main() {
    std::optional<int> n;
    std::optional<std::optional<int>> outer(n);
    std::optional<long> dest(n);
    if (!outer || *outer || dest) return 1;
    n = 42;
    dest = n;
    n = std::nullopt;
    return *dest;
}
