/* cf-test
purpose = "The element type of a const integer sequence is the original integral type and get returns its value."
clauses = ["intseq.binding","dcl.struct.bind"]
mode = "constexpr"
years = [26]
*/
#include <utility>
#include <type_traits>
using Values = std::integer_sequence<int,10,12,20>;
static_assert(std::is_same_v<std::tuple_element_t<0,const Values>,int>);
static_assert(std::get<2>(Values{}) == 20);
constexpr int f() {
    auto [a,b,c] = Values{};
    return a+b+c;
}
static_assert(f() == 42);
