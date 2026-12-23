/* cf-test
purpose = "Check the error category interface and system exception base."
clauses = ["syserr.errcat.overview","syserr.syserr.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
#include <type_traits>
static_assert(std::is_base_of_v<std::runtime_error, std::system_error>);
static_assert(std::has_virtual_destructor_v<std::error_category>);
static_assert(std::is_abstract_v<std::error_category>);
static_assert(!std::is_copy_constructible_v<std::error_category>);
int main() { return 42; }
