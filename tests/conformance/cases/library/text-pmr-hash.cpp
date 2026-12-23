/* cf-test
purpose = "Polymorphic string hashing agrees with the corresponding counted view."
clauses = ["basic.string.hash","string.view.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
#include <string>
int main() {
  std::pmr::unsynchronized_pool_resource r;
  std::pmr::string s("A\0B", 3, &r);
  return std::hash<std::pmr::string>{}(s) ==
                 std::hash<std::string_view>{}(std::string_view(s))
             ? 42
             : 1;
}
