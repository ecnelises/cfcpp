/* cf-test
purpose = "Copy shared readers and retain one value address across multiple calls."
clauses = ["futures.promise", "futures.shared.future"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <type_traits>
using F = std::future<int>;
using S = std::shared_future<int>;
static_assert(!std::is_copy_constructible_v<F>);
static_assert(std::is_nothrow_move_constructible_v<F>);
static_assert(std::is_nothrow_copy_constructible_v<S>);
static_assert(std::is_nothrow_move_assignable_v<S>);
static_assert(std::is_nothrow_constructible_v<S, F &&>);
static_assert(std::is_same_v<decltype(std::declval<F &>().get()), int>);
static_assert(
    std::is_same_v<decltype(std::declval<const S &>().get()), const int &>);
int main() {
  std::promise<int> p, q;
  auto f = p.get_future();
  auto s = f.share();
  S a, b;
  a = s;
  b = std::move(a);
  swap(p, q);
  q.set_value(42);
  const int &r = b.get();
  return !f.valid() && !a.valid() && &r == &s.get() ? r : 0;
}
