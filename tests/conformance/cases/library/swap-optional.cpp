/* cf-test
purpose = "Engaged optionals use a hidden nonthrowing swap even when the payload has no move assignment."
clauses = ["optional.swap","optional.specalg","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <optional>
struct X {
    int n;
    X(int v):n(v){}
    X(X&&)=default;
    X& operator=(X&&)=delete;
    friend void swap(X& a, X& b) noexcept {std::swap(a.n,b.n);}
};
int main(){
    std::optional<X> a(std::in_place,12),b(std::in_place,30);
    static_assert(noexcept(a.swap(b)));
    std::swap(a,b);
    if(a->n!=30) return 1;
    return a->n+b->n;
}
