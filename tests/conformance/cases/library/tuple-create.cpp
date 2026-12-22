/* cf-test
purpose = "make_tuple decays its argument types and get by type or index returns references with the requested cv qualifiers."
clauses = ["tuple.creation","tuple.helper","tuple.elem"]
mode = "run"
result = 42
*/
#include <tuple>
#include <type_traits>
int main() {
    const int a=2;
    auto t=std::make_tuple(a,3L,37);
    static_assert(std::is_same_v<decltype(t),std::tuple<int,long,int>>);
    const auto& [x,y,z]=t;
    static_assert(std::is_same_v<decltype(y),const long>);
    std::get<long>(t) += 1;
    return std::get<0>(t)+y+z-1;
}
