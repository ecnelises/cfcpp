export module semantic_using_plain;
namespace detail {
export inline int pick(long) { return 42; }
} // namespace detail
export namespace API {
using detail::pick;
}
namespace detail {
inline int pick(int) { return 0; }
} // namespace detail
