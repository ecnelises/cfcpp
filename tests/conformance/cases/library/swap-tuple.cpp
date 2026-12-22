/* cf-test
purpose = "Specialized tuple swap exchanges the referents of tied lvalues."
clauses = ["tuple.swap","tuple.special","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <tuple>
int main(){
    int a=0, b=40, x=2, y=41;
    auto t=std::tie(a,b);
    auto s=std::tie(x,y);
    static_assert(noexcept(std::swap(t,s)));
    std::swap(t,s);
    return a+y;
}
