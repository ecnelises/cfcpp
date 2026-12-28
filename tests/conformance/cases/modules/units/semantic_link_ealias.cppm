export module semantic_link_ealias;
namespace detail {
enum class Hidden { answer = 42 };
using item = Hidden;
} // namespace detail
export using detail::item;
