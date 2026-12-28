export module semantic_link_chaina;
namespace detail {
struct Hidden {
  int x;
};
using item = Hidden;
} // namespace detail
namespace middle {
using detail::item;
}
export using middle::item;
