/* cf-test
purpose = "Restore the new-delete resource by resetting the default pointer."
clauses = ["mem.res.global","mem.res.public"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  auto old = p::get_default_resource();
  auto n = p::null_memory_resource();
  if (p::set_default_resource(n) != old || p::get_default_resource() != n)
    return 1;
  return p::set_default_resource(nullptr) == n &&
                 p::get_default_resource() == p::new_delete_resource()
             ? 42
             : 1;
}
