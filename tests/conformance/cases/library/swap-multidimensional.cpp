/* cf-test
purpose = "The array swap overload recursively exchanges corresponding subarrays and propagates noexcept."
clauses = ["utility.swap","meta.unary.prop","swappable.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
static_assert(std::is_nothrow_swappable_v<int[2][3]>);
int main(){int a[2][3]={{1,2,3},{4,5,6}}, b[2][3]={{21,3,27},{5,8,15}};std::swap(a,b);return a[0][0]+a[1][2]+b[1][2];}
