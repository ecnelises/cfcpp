/* cf-test
purpose = "Reference wrapper comparisons forward to the values, including between mutable and const referents."
clauses = ["refwrap.comparisons"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
#include <compare>
struct A {
    int k;
    bool operator==(const A&) const = default;
    auto operator<=>(const A&) const = default;
};
int main() {
    A x{20}, y{22};
    auto a = std::ref(x);
    auto b = std::cref(y);
    return a < b && a == x && a != b ? 42 : 1;
}
