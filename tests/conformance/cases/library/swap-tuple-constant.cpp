/* cf-test
purpose = "A constexpr exchange of heterogeneous tuples swaps every element exactly once."
clauses = ["tuple.swap","tuple.special","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <tuple>
constexpr int f(){
    std::tuple<int,long,int> a{1,2,3},b{10,20,30};
    std::swap(a,b);
    return std::get<2>(a)+std::get<1>(b)+std::get<0>(a);
}
static_assert(f()==42);
int main(){return f();}
