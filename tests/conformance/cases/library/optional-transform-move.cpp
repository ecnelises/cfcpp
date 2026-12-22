/* cf-test
purpose = "An rvalue optional forwards the contained value as an rvalue to transform."
clauses = ["optional.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <optional>
#include <memory>
int main() {
    auto x = std::make_optional(std::make_unique<int>(42));
    auto n = std::move(x).transform([](std::unique_ptr<int>&& value) { return *value; });
    return *n;
}
