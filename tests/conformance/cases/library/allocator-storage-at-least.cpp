/* cf-test
purpose = "Make the final slot from allocate_at_least accessible."
clauses = ["allocator.members","new.delete.single"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = { __cpp_lib_allocate_at_least = 202302 }
*/
#include <memory>
#include <cstdlib>
int main() {
  std::allocator<int> a;
  auto r = a.allocate_at_least(4);
  if (r.count < 4)
    return 1;
  auto p = r.ptr + r.count - 1;
  std::construct_at(p, 42);
  int n = *p;
  std::destroy_at(p);
  a.deallocate(r.ptr, 4);
  return n;
}
