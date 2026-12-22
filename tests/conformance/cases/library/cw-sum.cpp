/* cf-test
purpose = "The result type of constant addition encodes the computed value"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
using N = decltype(std::cw<40> + std::cw<2>);
static_assert(std::is_same_v<N, std::constant_wrapper<42>>);
int main() { return N::value; }
