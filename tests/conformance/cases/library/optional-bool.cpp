/* cf-test
purpose = "Converting to optional of bool converts the contained integer. The source engagement flag is not a substitute for its value."
clauses = ["optional.ctor"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <optional>
int main() {
    std::optional<int> zero(0), absent;
    std::optional<bool> a(zero), b(std::move(absent));
    if (!a || *a || b) return 1;
    return 42;
}
