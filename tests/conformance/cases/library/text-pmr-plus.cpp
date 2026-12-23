/* cf-test
purpose = "Concatenating a left lvalue and right rvalue retains the right resource."
clauses = ["string.op.plus","mem.poly.allocator.class"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
#include <string>
int main() {
  std::pmr::monotonic_buffer_resource x, y;
  std::pmr::string a(52, 'a', &x);
  std::pmr::string b("b", &y);
  auto c = a + std::move(b);
  return c.get_allocator().resource() == &y && c.size() == 53 && c[52] == 'b'
             ? 42
             : 1;
}
