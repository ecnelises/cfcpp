/* cf-test
purpose = "Compare the global singleton resources by identity."
clauses = ["mem.res.global","mem.res.public"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  auto a = p::new_delete_resource();
  auto b = p::null_memory_resource();
  return *a != *b && *a == *a && b->is_equal(*b) ? 42 : 1;
}
