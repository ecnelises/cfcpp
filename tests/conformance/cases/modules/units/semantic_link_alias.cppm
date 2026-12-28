export module semantic_link_alias;
namespace detail {
struct Hidden {
  int x;
};
using item = Hidden;
} // namespace detail
export using detail::item;
