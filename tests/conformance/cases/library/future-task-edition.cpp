/* cf-test
purpose = "Expose allocator-extended task construction only in the C++26 edition."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <memory>
struct Callable {
  int operator()() const { return 0; }
};
using T = std::packaged_task<int()>;
static_assert(std::is_constructible_v<T, std::allocator_arg_t,
                                      std::allocator<int>, Callable> ==
              (__cplusplus >= 202603L));
static_assert(!std::uses_allocator_v<T, std::allocator<int>>);
int main() { return 42; }
