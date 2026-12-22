/* cf-test
purpose = "Concatenation retains declared references and omits the elements of empty tuples and arrays."
clauses = ["tuple.creation","tuple.elem"]
mode = "run"
result = 42
*/
#include <tuple>
#include <utility>
#include <array>
#include <type_traits>
int main() {
    int n=0;
    auto t=std::tuple_cat(std::tie(n), std::make_pair(20,22L), std::array<int,0>{});
    static_assert(std::is_same_v<decltype(t), std::tuple<int&,int,long>>);
    std::get<0>(t)=std::get<1>(t)+std::get<2>(t);
    static_assert(std::tuple_size_v<decltype(std::tuple_cat())> == 0);
    return n;
}
