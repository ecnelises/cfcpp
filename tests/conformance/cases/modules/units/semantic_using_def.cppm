export module semantic_using_def;
namespace A {
inline int pick(long) { return 42; }
} // namespace A
namespace API {
export template<class T> int run(T);
using A::pick;
export template<class T> int run(T v) { return pick(v); }
} // namespace API
