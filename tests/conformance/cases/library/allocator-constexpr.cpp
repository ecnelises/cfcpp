/* cf-test
purpose = "Allocation, element construction, destruction and deallocation may be balanced within one constant evaluation."
clauses = ["allocator.members","specialized.construct","specialized.destroy","expr.const"]
mode = "constexpr"
*/
#include <memory>
constexpr int test() {
    std::allocator<int> a;
    int *p=a.allocate(2);
    std::construct_at(p,2);
    std::construct_at(p+1,40);
    int sum=p[0]+p[1];
    std::destroy_n(p,2);
    a.deallocate(p,2);
    return sum;
}
static_assert(test()==42);
