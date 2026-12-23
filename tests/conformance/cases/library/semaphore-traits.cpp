/* cf-test
purpose = "Check counting limits, binary aliases and the noncopyable synchronization types."
clauses = ["thread.sema.cnt", "thread.latch.class", "thread.barrier.class"]
mode = "run"
result = 42
hosted = true
*/
#include <barrier>
#include <latch>
#include <semaphore>
#include <type_traits>
#include <version>
static_assert(__cpp_lib_semaphore == 201907L && __cpp_lib_latch == 201907L);
#if __cplusplus >= 202302L
static_assert(__cpp_lib_barrier == 202302L);
#else
static_assert(__cpp_lib_barrier == 201907L);
#endif
static_assert(std::counting_semaphore<17>::max() >= 17);
static_assert(std::counting_semaphore<0>::max() >= 0);
static_assert(
    std::is_same_v<std::binary_semaphore, std::counting_semaphore<1>>);
static_assert(!std::is_copy_constructible_v<std::latch>);
static_assert(!std::is_move_constructible_v<std::binary_semaphore>);
static_assert(!std::is_move_constructible_v<std::barrier<>>);
static_assert(std::is_move_assignable_v<std::barrier<>::arrival_token>);
int main() {
  std::counting_semaphore s(1);
  s.acquire();
  return std::latch::max() > 0 && std::barrier<>::max() > 0 ? 42 : 1;
}
