/* cf-test
purpose = "When allocation of shared ownership storage fails, the supplied deleter is invoked exactly once on the original pointer."
clauses = ["util.smartptr.shared.const","except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
template<class T> struct Fail {
    using value_type = T;
    Fail() = default;
    template<class U> Fail(const Fail<U>&) noexcept {}
    T* allocate(std::size_t) { throw std::bad_alloc{}; }
    void deallocate(T*,std::size_t) noexcept {}
    template<class U> bool operator==(const Fail<U>&) const noexcept { return true; }
};
struct Delete {
    int* p;
    void operator()(int* value) { *p += *value; delete value; }
};
int main() {
    int result = 0;
    try {
        std::shared_ptr<int> p(new int(42),Delete{&result},Fail<int>{});
    } catch (const std::bad_alloc&) {
        return result;
    }
    return 1;
}
