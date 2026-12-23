/* cf-test
purpose = "Construct and destroy an object in storage with explicit alignment."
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
  auto ptr = r->allocate(4, alignof(int));
  auto i = std::construct_at(static_cast<int *>(ptr), 42);
  auto x = *i;
  std::destroy_at(i);
  r->deallocate(ptr, 4, alignof(int));
  return x;
}
