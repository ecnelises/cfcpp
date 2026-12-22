/* cf-test
purpose = "Specialized pair swap preserves the bindings of reference elements."
clauses = ["pairs.spec","pairs.pair","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
int main(){
    int a=0, b=40, x=2, y=41;
    std::pair<int&,int&> t{a,b}, s{x,y};
    static_assert(noexcept(std::swap(t,s)));
    std::swap(t,s);
    return a+y;
}
