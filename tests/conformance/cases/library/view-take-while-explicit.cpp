/* cf-test
purpose = "The two-argument take_while_view constructor becomes explicit in the later drafts."
clauses = ["range.take.while.overview", "range.take.while.view", "over.match.list"]
mode = "constexpr"
[cxx23]
mode = "diagnose"
code = "E.init.explicit"
[cxx26]
mode = "diagnose"
code = "E.init.explicit"
*/
#include <ranges>
struct Pred { bool operator()(int n) const { return n > 0; } };
using Base = std::ranges::empty_view<int>;
using View = std::ranges::take_while_view<Base, Pred>;
View v = {Base{}, Pred{}}; // cf-fail
static_assert(std::ranges::view<decltype(v)>);
