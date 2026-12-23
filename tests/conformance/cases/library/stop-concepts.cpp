/* cf-test
purpose = "Recognize ordinary, in-place and never-stoppable tokens and reject non-token arguments."
clauses = ["stoptoken.concepts", "stoptoken.never"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <stop_token>
static_assert(std::stoppable_token<std::stop_token>);
static_assert(std::stoppable_token<std::inplace_stop_token>);
static_assert(std::stoppable_token<std::never_stop_token>);
static_assert(!std::stoppable_token<int>);
static_assert(std::unstoppable_token<std::never_stop_token>);
static_assert(!std::unstoppable_token<std::inplace_stop_token>);
static_assert(!std::unstoppable_token<std::stop_token>);
int main() { return 42; }
