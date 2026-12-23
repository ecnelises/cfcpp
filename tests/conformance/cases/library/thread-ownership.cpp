/* cf-test
purpose = "Swapping and assigning running threads preserves identities and transfers join rights."
clauses = ["thread.thread.assign", "thread.thread.algorithm", "thread.thread.member", "thread.thread.id"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

#include <type_traits>
static_assert(!std::is_copy_constructible_v<std::thread>);
static_assert(!std::is_copy_assignable_v<std::thread>);
static_assert(std::is_nothrow_move_constructible_v<std::thread>);
static_assert(std::is_nothrow_move_assignable_v<std::thread>);
int main() {
  std::thread::id x, y;
  std::thread a([&] { x = std::this_thread::get_id(); });
  std::thread b([&] { y = std::this_thread::get_id(); });
  auto first = a.get_id(), second = b.get_id();
  auto handle = b.native_handle();
  std::swap(a, b);
  if (first == second || b.get_id() != first || a.native_handle() != handle)
    return 1;
  std::thread c;
  c = std::move(b);
  if (b.joinable() || c.get_id() != first)
    return 2;
  c.join();
  a.join();
  return first == x && second == y && !a.joinable() &&
                 c.get_id() == std::thread::id{}
             ? 42
             : 3;
}
