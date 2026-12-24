/* cf-test
purpose = "Keep the selected polymorphic resource through capture allocation and a copy."
clauses = ["re.results.const", "re.results.all", "re.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
#include <regex>
int main() {
  std::byte bytes[2048];
  std::pmr::monotonic_buffer_resource pool(bytes, sizeof(bytes),
                                           std::pmr::null_memory_resource());
  std::pmr::cmatch m(&pool);
  if (!std::regex_search("10:42", m, std::regex("([0-9]+):([0-9]+)")))
    return 1;
  std::pmr::cmatch copy(m, &pool);
  if (m.get_allocator().resource() != &pool || copy != m)
    return 2;
  std::pmr::string fmt("$2/$1");
  return m.format(fmt) == "42/10" ? 42 : 3;
}
