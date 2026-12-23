/* cf-test
purpose = "A never-stop registration can be constructed without moving or invoking its initializer."
clauses = ["stoptoken.never", "stoptoken.concepts"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <stop_token>
struct Fn {
  Fn() = default;
  Fn(const Fn &) = delete;
  void operator()() = delete;
};
static_assert(!std::never_stop_token::stop_possible());
static_assert(!std::never_stop_token::stop_requested());
static_assert(std::never_stop_token{} == std::never_stop_token{});
int main() {
  std::never_stop_token tok;
  Fn f;
  std::stop_callback_for_t<std::never_stop_token, Fn> cb(tok, f);
  return !tok.stop_possible() ? 42 : 1;
}
