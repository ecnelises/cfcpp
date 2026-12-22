/* cf-test
purpose = "The pack indexing specifier denotes the type at the selected position."
clauses = ["dcl.type.pack.index"]
mode = "constexpr"
years = [26]
*/
#include <type_traits>
template<class... Ts> using second = Ts...[1];
static_assert(std::is_same_v<second<char, int, float>, int>);
