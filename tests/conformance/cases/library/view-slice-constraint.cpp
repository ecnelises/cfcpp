/* cf-test
purpose = "Taking requires a viewable range and a convertible difference"
clauses = ["range.take.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
template <class R, class N>
concept CanTake =
    requires(R &&r, N n) { std::views::take(std::forward<R>(r), n); };
static_assert(CanTake<int (&)[3], int> && !CanTake<int, int> &&
              !CanTake<int (&)[2], int *>);
int main() { return 42; }
