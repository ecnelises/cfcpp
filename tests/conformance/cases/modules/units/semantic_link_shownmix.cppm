export module semantic_link_shownmix;
namespace detail {
extern "C++" {
inline int item(int x) { return x; }
}
export inline int item(long) { return 0; }
} // namespace detail
export using detail::item;
