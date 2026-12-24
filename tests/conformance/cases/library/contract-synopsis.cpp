/* cf-test
purpose = "Expose the freestanding violation interface and delete copying and assignment."
clauses = ["contracts.syn", "support.contract.violation", "support.contract.enum"]
mode = "run"
result = 42
years = [26]
*/
#include <cassert>
#include <contracts>
#include <type_traits>
namespace c = std::contracts;
using V = c::contract_violation;
static_assert(!std::is_constructible_v<V>);
static_assert(!std::is_copy_constructible_v<V>);
static_assert(!std::is_move_constructible_v<V>);
static_assert(!std::is_copy_assignable_v<V>);
static_assert(std::is_destructible_v<V>);
static_assert(int(c::assertion_kind::assert) == 3);
static_assert(int(c::evaluation_semantic::observe) == 2);
static_assert(int(c::detection_mode::evaluation_exception) == 2);
int main() { return 42; }
