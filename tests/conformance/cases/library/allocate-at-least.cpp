/* cf-test
purpose = "allocate_at_least reports storage for at least the requested number of elements."
clauses = ["allocator.members"]
mode = "run"
reference_requires = { __cpp_lib_allocate_at_least = 202302 }
result = 42
hosted = true
years = [23,26]
*/
#include <memory>
#if __cpp_lib_allocate_at_least < 202302L
#error missing feature-test macro in memory
#endif
int main() {
    std::allocator<int> a;
    auto [p,n]=a.allocate_at_least(3);
    if(n<3) return 1;
    std::construct_at(p+2,42);
    int result=p[2];
    std::destroy_at(p+2);
    a.deallocate(p,n);
    return result;
}
