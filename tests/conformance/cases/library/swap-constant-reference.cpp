/* cf-test
purpose = "C++23 const pairs and tuples of references can swap the referred-to objects."
clauses = ["pairs.spec","tuple.special","swappable.requirements"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <tuple>
int main(){
    int a=0, b=40, x=2, y=41;
    const std::pair<int&,int&> t{a,b}, s{x,y};
    std::swap(t,s);
    if(a!=2 || b!=41 || x!=0 || y!=40)return 1;
    const auto l=std::tie(a,y);
    const auto r=std::tie(x,b);
    std::swap(l,r);
    return b+x;
}
