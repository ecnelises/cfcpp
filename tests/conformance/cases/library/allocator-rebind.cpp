/* cf-test
purpose = "Absent nested members use allocator defaults and rebind replaces only the element type, with an explicit legacy rebind taking priority."
clauses = ["allocator.traits.types","pointer.traits.types"]
mode = "constexpr"
*/
#include <memory>
#include <type_traits>
template<class T, class Tag> struct A {
    using value_type = T;
    using difference_type = int;
    Tag* state;
    explicit A(Tag* p) noexcept : state(p) {}
    template<class U> A(const A<U,Tag>& other) noexcept : state(other.state) {}
    T* allocate(unsigned n) { return std::allocator<T>{}.allocate(n); }
    void deallocate(T* p, unsigned n) noexcept { std::allocator<T>{}.deallocate(p,n); }
    template<class U> bool operator==(const A<U,Tag>& other) const noexcept {
        return state == other.state;
    }
};
template<class Tag, class T> struct B {
    using value_type = T;
    template<class U> struct rebind { using other = B<Tag,U>; };
    B() = default;
    template<class U> B(const B<Tag,U>&) noexcept {}
    T* allocate(std::size_t n) { return std::allocator<T>{}.allocate(n); }
    void deallocate(T* p, std::size_t n) noexcept { std::allocator<T>{}.deallocate(p,n); }
    template<class U> bool operator==(const B<Tag,U>&) const noexcept { return true; }
};
using X = std::allocator_traits<A<int, char>>;
using Y = std::allocator_traits<B<char, int>>;
static_assert(std::is_same_v<X::const_pointer, const int*>);
static_assert(std::is_same_v<X::size_type, unsigned int>);
static_assert(!X::propagate_on_container_move_assignment::value);
static_assert(!X::is_always_equal::value);
static_assert(std::is_same_v<X::rebind_alloc<long>, A<long, char>>);
static_assert(std::is_same_v<X::rebind_traits<long>, std::allocator_traits<A<long, char>>>);
static_assert(std::is_same_v<Y::rebind_alloc<float>, B<char, float>>);
static_assert(std::is_same_v<Y::rebind_traits<float>::rebind_alloc<int>, B<char, int>>);
