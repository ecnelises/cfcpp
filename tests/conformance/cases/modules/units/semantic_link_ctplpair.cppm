export module semantic_link_ctplpair;
namespace detail {
extern "C++" {
inline int item(long) { return 0; }
}
extern "C++" {
template<class T> int item(T x) { return x; }
}
} // namespace detail
export using detail::item;
