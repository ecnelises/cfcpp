/* cf-test
purpose = "Transform on a reference optional preserves an lvalue result. Construction from a value optional aliases its element."
clauses = ["optional.ref.monadic","optional.ref.ctor","optional.ref.observe"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <optional>
int main() {
    std::optional<int> value(40);
    std::optional<int&> ref = value;
    std::optional<const int&> observer = ref;
    auto result = ref.transform([](int& v) -> int& { return v; });
    static_assert(std::is_same_v<decltype(result), std::optional<int&>>);
    *result += 2;
    return *observer;
}
