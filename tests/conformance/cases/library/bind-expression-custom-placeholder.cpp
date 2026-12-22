/* cf-test
purpose = "A specialized placeholder trait enables placeholder substitution for a user type"
clauses = ["func.bind.isplace","func.bind.bind"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
struct Second {};
template <>
struct std::is_placeholder<Second> : std::integral_constant<int, 2> {};
int main() { return std::bind(std::identity{}, Second{})(2, 42); }
