export module semantic_link_cchain;
namespace detail {
extern "C++" {
inline int item(int x) { return x; }
}
} // namespace detail
namespace mid {
using detail::item;
}
export using mid::item;
