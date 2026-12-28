export module semantic_using_aliasid;
namespace detail {
template<class T> int pick(T) { return 42; }
} // namespace detail
namespace API {
using detail::pick;
export template<class T> int run(T v) { return pick<T>(v); }
} // namespace API
