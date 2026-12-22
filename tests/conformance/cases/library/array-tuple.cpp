/* cf-test
purpose = "References obtained from array get and structured binding designate the array's elements."
clauses = ["array.tuple","dcl.struct.bind"]
mode = "constexpr"
*/
#include <array>
#include <type_traits>
constexpr int sum() {
    std::array<int,2> v{20,22};
    auto& [x,y] = v;
    x += std::get<1>(v);
    return std::get<0>(v);
}
static_assert(sum() == 42);
static_assert(std::tuple_size_v<std::array<int,0>> == 0);
static_assert(std::is_same_v<std::tuple_element_t<1,const std::array<int,2>>,const int>);
