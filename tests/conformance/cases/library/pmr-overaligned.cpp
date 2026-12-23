/* cf-test
purpose = "Check a dynamically requested alignment greater than max_align_t."
clauses = ["mem.res.global","mem.res.public"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  auto r = p::new_delete_resource();
  auto ptr = r->allocate(12, 128);
  int n = reinterpret_cast<std::size_t>(ptr) % 128;
  r->deallocate(ptr, 12, 128);
  return n == 0 ? 42 : 1;
}
