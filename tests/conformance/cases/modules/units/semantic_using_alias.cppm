export module semantic_using_alias;
namespace detail {
inline int pick(long) { return 42; }
} // namespace detail
namespace API {
using detail::pick;
export template<class T> int run(T v) { return pick(v); }
} // namespace API
