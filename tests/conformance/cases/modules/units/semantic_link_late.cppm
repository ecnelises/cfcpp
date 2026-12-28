export module semantic_link_late;
namespace detail {
export inline int item(int a) { return a; }
} // namespace detail
export using detail::item;
namespace detail {
inline int item(long) { return 0; }
} // namespace detail
