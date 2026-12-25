/* cf-test
purpose = "Reject void and arity mismatches through immediate constraints."
clauses = ["range.zip.transform.overview", "range.zip.transform.view"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;
template <class F, class... R>
concept CanZip = requires(F f, R&&... r) {
  views::zip_transform(f, forward<R>(r)...);
};
using A = int (&)[3];
static_assert(!CanZip<decltype([] {})>);
static_assert(!CanZip<decltype([](int) {}), A>);
static_assert(!CanZip<decltype([](int) { return 0; }), A, A>);
static_assert(CanZip<decltype([](int, int) { return 42; }), A, A>);
int main() { return 42; }
