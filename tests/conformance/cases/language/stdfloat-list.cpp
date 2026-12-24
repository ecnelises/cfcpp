/* cf-test
purpose = "A floating-point constant within range may lose precision during list initialization."
clauses = ["dcl.init.list"]
mode = "run"
result = 42
*/
#include <limits>
constexpr float fraction{0.1};
constexpr float midpoint{0x1.000001p0};
constexpr float tiny{0x1p-149};
static_assert(fraction == 0.1f && midpoint == 1.0f && tiny > 0);
#if __cplusplus >= 202603L
constexpr float inf{std::numeric_limits<double>::infinity()};
static_assert(inf == std::numeric_limits<float>::infinity());
#endif
int main() { return 42; }
