/* cf-test
purpose = "A wrapper around a function invokes the referred function with the forwarded arguments."
clauses = ["refwrap.invoke","refwrap.helpers"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int inc(int x) noexcept { return x + 1; }
int main() {
    auto fn = std::ref(inc);
    auto copy = std::ref(fn);
    static_assert(std::is_same_v<decltype(copy), decltype(fn)>);
    return copy(41);
}
