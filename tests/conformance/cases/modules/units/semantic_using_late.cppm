export module semantic_using_late;
namespace detail {
inline int pick(int) { return 0; }
} // namespace detail
namespace API {
inline int pick(long) { return 42; }
export template<class T> int run(T v) { return pick(v); }
using detail::pick;
} // namespace API
