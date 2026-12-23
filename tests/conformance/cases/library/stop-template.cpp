/* cf-test
purpose = "Require a callback template and accept constant initialization of in-place tokens."
clauses = ["stoptoken.concepts", "stopsource.inplace.mem"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <stop_token>
struct X {
  static constexpr bool stop_requested() noexcept { return false; }
  static constexpr bool stop_possible() noexcept { return false; }
  bool operator==(const X &) const = default;
};
struct Y : X {
  template <class> using callback_type = unsigned;
};
struct Z : X {
  using callback_type = unsigned;
};
static_assert(!std::stoppable_token<X>);
static_assert(std::unstoppable_token<Y>);
static_assert(!std::stoppable_token<Z>);
static_assert(
    std::is_same_v<std::stop_callback_for_t<std::stop_token, void (*)()>,
                   std::stop_callback<void (*)()>>);
constinit std::inplace_stop_source source;
constexpr auto token = source.get_token();
int main() { return token.stop_possible() ? 42 : 1; }
