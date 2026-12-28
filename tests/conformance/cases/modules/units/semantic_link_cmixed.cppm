export module semantic_link_cmixed;
namespace detail {
extern "C++" {
inline int item(int x) { return x; }
}
extern "C++" {
inline int item(long) { return 0; }
}
} // namespace detail
export using detail::item;
