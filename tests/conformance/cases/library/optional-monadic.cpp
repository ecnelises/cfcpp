/* cf-test
purpose = "The engaged monadic chain forwards a mutable reference, changes the value type and skips the fallback."
clauses = ["optional.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <optional>
int main() {
    std::optional<int> input(20);
    int calls = 0;
    auto result = input.transform([](int& x) { return ++x; })
        .and_then([](int x) { return std::optional<long>(x * 2); })
        .or_else([&] { ++calls; return std::optional<long>(1); });
    static_assert(std::is_same_v<decltype(result), std::optional<long>>);
    return *input == 21 && !calls ? result.value() : 2;
}
