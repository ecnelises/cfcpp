/* cf-test
purpose = "Preserve a supplied allocator, including capture failure, copies and moves between resources."
clauses = ["stacktrace.syn", "stacktrace.basic.cons", "stacktrace.basic.obs", "stacktrace.basic.cmp"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <memory_resource>
#include <stacktrace>
namespace p = std::pmr;
int main() {
  auto fail = p::null_memory_resource();
  auto empty = p::stacktrace::current(fail);
  if (!empty.empty() || empty.get_allocator().resource() != fail)
    return 1;
  alignas(16) unsigned char buf[128];
  p::monotonic_buffer_resource r(buf, sizeof buf, fail);
  auto s = p::stacktrace::current(0, 1, &r);
  if (s.size() != 1 || s.get_allocator().resource() != &r ||
      s <= std::stacktrace{})
    return 2;
  p::stacktrace copy(s, &r);
  p::stacktrace moved(std::move(copy), p::new_delete_resource());
  return moved == s &&
                 moved.get_allocator().resource() == p::new_delete_resource() &&
                 empty == std::stacktrace{}
             ? 42
             : 3;
}
