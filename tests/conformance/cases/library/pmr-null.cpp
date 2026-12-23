/* cf-test
purpose = "The null resource always throws bad_alloc."
clauses = ["mem.res.global","mem.res.public"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  try {
    auto p = std::pmr::null_memory_resource()->allocate(1);
    return 0;
  } catch (const std::bad_alloc &) {
    return 42;
  }
}
