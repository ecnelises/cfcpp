/* cf-test
purpose = "An optional of a const object supports emplacement and reset while providing read-only access."
clauses = ["optional.assign","optional.mod","optional.observe"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
int main() {
    std::optional<const int> a;
    a.emplace(1);
    a.reset();
    auto& item = a.emplace(42);
    static_assert(std::is_same_v<decltype(item), const int&>);
    return *a;
}
