export module semantic_using_repeated;
namespace detail {
inline int pick(long) { return 20; }
} // namespace detail
namespace API {
using detail::pick;
export template<class T> int first(T x) { return pick(x); }
} // namespace API
namespace detail {
inline int pick(int) { return 22; }
} // namespace detail
namespace API {
using detail::pick;
export template<class T> int run(T v) { return pick(v); }
} // namespace API
