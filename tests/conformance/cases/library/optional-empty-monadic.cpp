/* cf-test
purpose = "For empty optionals only or_else invokes its function and it can supply a value."
clauses = ["optional.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <optional>
int main() {
    const std::optional<int> input;
    int calls = 0;
    auto result = input.and_then([&](int x) { ++calls; return std::optional<int>(x); })
        .transform([&](int x) { ++calls; return x * 2; })
        .or_else([&] { ++calls; return std::optional<int>(42); });
    return calls == 1 ? result.value_or(1) : 2;
}
