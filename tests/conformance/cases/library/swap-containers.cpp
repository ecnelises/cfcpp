/* cf-test
purpose = "Nonassignable elements may be exchanged by array swap and iterator swap through their associated customization."
clauses = ["array.special","alg.swap","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <array>
#include <algorithm>
struct Element {
    int n;
    Element& operator=(const Element&)=delete;
    friend void swap(Element& a, Element& b) noexcept {std::swap(a.n,b.n);}
};
int main(){
    std::array<Element,2> a{{{1},{2}}}, b{{{40},{41}}};
    static_assert(noexcept(a.swap(b)));
    std::swap(a,b);
    std::iter_swap(a.begin(),b.begin()+1);
    return a[0].n + b[1].n;
}
