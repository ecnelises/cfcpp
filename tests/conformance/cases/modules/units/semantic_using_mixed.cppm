export module semantic_using_mixed;
namespace detail {
inline int pick(long) { return 42; }
template<class T> int pick(T *) { return 42; }
} // namespace detail
namespace API {
using detail::pick;
export template<class T> int run(T v) { return pick(v); }
} // namespace API
