/* cf-test
purpose = "The repeat adaptor rejects Boolean and floating-point bounds"
clauses = ["range.repeat.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
template <class B>
concept CanRepeat = requires(B b) { std::views::repeat(0, b); };
static_assert(!CanRepeat<bool> && !CanRepeat<double> && CanRepeat<unsigned>);
int main() { return 42; }
