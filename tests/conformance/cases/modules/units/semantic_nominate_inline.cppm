export module semantic_nominate_inline;
namespace API {
inline namespace A {
inline int pick(int) { return 42; }
} // namespace A
inline int pick(long) { return 1; }
} // namespace API
export template<class T> int run(T x) { return API::pick(x); }
