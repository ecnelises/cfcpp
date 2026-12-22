/* cf-test
purpose = "The object observers preserve cvref qualifiers while dereferencing a void success returns void."
clauses = ["expected.object.obs","expected.void.obs"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
using R = std::expected<int, long>;
static_assert(std::is_same_v<decltype(*std::declval<R &>()), int &>);
static_assert(
    std::is_same_v<decltype(*std::declval<const R &>()), const int &>);
static_assert(std::is_same_v<decltype(std::declval<R &&>().value()), int &&>);
static_assert(
    std::is_same_v<decltype(std::declval<const R &&>().value()), const int &&>);
static_assert(std::is_same_v<decltype(std::declval<const R &&>().error()),
                             const long &&>);
static_assert(std::is_same_v<decltype(std::declval<R &>().error()), long &>);
static_assert(std::is_same_v<
              decltype(*std::declval<std::expected<void, int> &>()), void>);
int main() { return 42; }
