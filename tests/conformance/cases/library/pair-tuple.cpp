/* cf-test
purpose = "Pair overloads of get preserve the type and value category and alias the selected field."
clauses = ["pair.astuple","tuple.helper"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
using P=std::pair<int,long>;
static_assert(std::tuple_size_v<const P> == 2);
static_assert(std::is_same_v<decltype(std::get<1>(P{0,0})),long&&>);
static_assert(std::is_same_v<decltype(std::get<0>(std::declval<const P&&>())),const int&&>);
int main() {
    P p{1,2};
    std::get<0>(p) = 3;
    std::get<long>(p) += 37;
    return std::get<int>(p) + std::get<1>(p);
}
