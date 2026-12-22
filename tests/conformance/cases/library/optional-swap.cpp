/* cf-test
purpose = "Swapping two engaged optionals exchanges their values, and swapping just one engaged transfers the value."
clauses = ["optional.swap","optional.specalg"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
int main() {
    std::optional<int> a(22), b(20), c;
    static_assert(noexcept(a.swap(b)));
    static_assert(noexcept(std::swap(b, c)));
    a.swap(b);
    std::swap(b, c);
    if (*a != 20 || b || *c != 22) return 1;
    return *a + *c;
}
