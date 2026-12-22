/* cf-test
purpose = "invoke_r converts a result to the requested type or discards a non-void result while preserving side effects."
clauses = ["func.invoke","func.require","meta.rel"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int main() {
    int n = 0;
    std::invoke_r<void>([&](int x) { n = x; return 1; }, 40);
    auto value = std::invoke_r<long>([](int i) { return i + 2; }, n);
    static_assert(std::is_same_v<decltype(value), long>);
    return value;
}
