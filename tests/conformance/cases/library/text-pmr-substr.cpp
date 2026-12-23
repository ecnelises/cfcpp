/* cf-test
purpose = "An rvalue substring uses the default allocator even when the source uses another resource."
clauses = ["string.substr","string.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <memory_resource>
#include <string>
int main() {
  std::pmr::monotonic_buffer_resource r;
  std::pmr::string s(66, '!', &r);
  auto t = std::move(s).substr(3, 33);
  return t.get_allocator().resource() == std::pmr::get_default_resource() &&
                 t.size() == 33 && t[0] == '!'
             ? 42
             : 0;
}
