export module semantic_using_fallback;
namespace detail {
inline int pick(long) { return 42; }
} // namespace detail
namespace API {
using detail::pick;
inline int pick(double) { return 0; }
export template<class T> int run(T v) { return pick(v); }
} // namespace API
