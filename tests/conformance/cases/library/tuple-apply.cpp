/* cf-test
purpose = "apply passes the elements to a callable and preserves its reference result including in a call with no elements."
clauses = ["tuple.apply","tuple.cnstr"]
mode = "run"
result = 42
*/
#include <tuple>
int main() {
    std::tuple t{1,40};
    auto select=[](int& x,int y) -> int& { x+=y; return x; };
    std::apply(select,t) += std::apply([]{ return 1; },std::make_tuple());
    return std::get<0>(t);
}
