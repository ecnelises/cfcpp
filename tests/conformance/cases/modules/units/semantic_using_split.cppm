export module semantic_using_split;
namespace A {
inline int pick(long) { return 42; }
} // namespace A
namespace B {
inline int pick(int) { return 42; }
} // namespace B
namespace API {
using A::pick;
using B::pick;
export template<class T> int run(T v) { return pick(v); }
} // namespace API
