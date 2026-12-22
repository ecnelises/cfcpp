/* cf-test
purpose = "An ADL operation taking proxy values by value can swap the objects they designate."
clauses = ["meta.rel","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
struct X {
    int* p;
    friend void swap(X a, X b) noexcept {std::swap(*a.p,*b.p);}
};
static_assert(std::is_nothrow_swappable_with_v<X,X>);
int main(){int a=7,b=42;swap(X{&a},X{&b});return a;}
