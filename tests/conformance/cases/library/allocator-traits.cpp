/* cf-test
purpose = "Allocator traits construct a non-default-constructible class at the requested address and destroy it once."
clauses = ["allocator.traits.members","specialized.construct","specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Entry {
    int *p;
    Entry(int& x,int delta) : p(&x) { x+=delta; }
    ~Entry() { ++*p; }
};
int main() {
    std::allocator<Entry> a;
    using Traits=std::allocator_traits<decltype(a)>;
    auto p=Traits::allocate(a,1);
    int n=20;
    Traits::construct(a,p,n,21);
    if (*p->p!=41) return 1;
    Traits::destroy(a,p);
    Traits::deallocate(a,p,1);
    return n;
}
