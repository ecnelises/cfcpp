/* cf-test
purpose = "Exclude view types from both explicit container overloads."
clauses = ["range.utility.conv.adaptors","range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
template <class C>
concept CanConvert = requires(int (&a)[2]) {
  std::ranges::to<C>(a);
  std::ranges::to<C>();
};
static_assert(!CanConvert<std::ranges::empty_view<int>>);
static_assert(CanConvert<std::vector<int>>);
int main() { return 42; }
