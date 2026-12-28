export module semantic_using_indirect;
namespace detail {
inline int pick(long) { return 42; }
} // namespace detail
namespace mid {
using detail::pick;
}
namespace API {
using mid::pick;
export template<class T> int run(T v) { return pick(v); }
} // namespace API
namespace detail {
inline int pick(int) { return 0; }
} // namespace detail
