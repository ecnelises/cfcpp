/* cf-test
purpose = "A non-type function target works with both binding orders during constant evaluation"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
constexpr int add(int x, int y) noexcept { return x + y; }
constexpr auto f = std::bind_front<add>(40);
static_assert(f(2) == 42);
int main() { return std::bind_back<add>(2)(40); }
