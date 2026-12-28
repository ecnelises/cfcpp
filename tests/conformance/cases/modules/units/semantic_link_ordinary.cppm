export module semantic_link_ordinary;
namespace detail {
inline int item(int a) { return a; }
} // namespace detail
using detail::item;
export inline int via(int a) { return item(a); }
