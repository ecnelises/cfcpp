/* cf-test
purpose = "Check the allocator selected by the polymorphic generator alias."
clauses = ["generator.syn","version.syn"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <memory_resource>
static_assert(
    std::same_as<std::pmr::generator<int>,
                 std::generator<int, void, std::pmr::polymorphic_allocator<>>>);
int main() { return 42; }
