/* cf-test
purpose = "Track the change in reverse view borrowing between the pinned C++20 and C++23 synopses"
clauses = ["ranges.syn", "range.reverse.view"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 0
*/
#include <ranges>
using Base = std::ranges::ref_view<int[2]>;
using View = std::ranges::reverse_view<Base>;
int main() { return std::ranges::borrowed_range<View> ? 42 : 0; }
