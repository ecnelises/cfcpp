export module semantic_link_cxx;
namespace detail {
extern "C++" {
inline int item(int a) { return a; }
}
} // namespace detail
export using detail::item;
