export module semantic_using_both;
namespace A {
template<class T> int pick(T) { return 20; }
} // namespace A
namespace API {
using A::pick;
export template<class U> int first(U x) { return pick(x); }
} // namespace API
namespace A {
template<class T> int pick(T *) { return 22; }
} // namespace A
namespace API {
using A::pick;
export template<class U> int run(U x) { return pick(x) + first(x); }
} // namespace API
