export module semantic_using_adl;
namespace detail {
inline int pick(int) { return 0; }
} // namespace detail
namespace API {
using detail::pick;
export template<class T> int run(T v) { return pick(v); }
} // namespace API
