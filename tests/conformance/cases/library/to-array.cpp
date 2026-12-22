/* cf-test
purpose = "Creating an array from a string literal removes const and includes the null terminator."
clauses = ["array.creation","temp.deduct.call"]
mode = "constexpr"
*/
#include <array>
#include <type_traits>
constexpr auto chars=std::to_array("abc");
static_assert(std::is_same_v<decltype(chars),const std::array<char,4>>);
static_assert(chars[2]=='c' && chars[3]=='\0');
