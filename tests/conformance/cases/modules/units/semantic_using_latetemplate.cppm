export module semantic_using_latetemplate;
namespace A {
template<class T> int pick(T) { return 0; }
} // namespace A
namespace API {
inline int pick(long) { return 42; }
export template<class T> int run(T v) { return pick(v); }
using A::pick;
} // namespace API
