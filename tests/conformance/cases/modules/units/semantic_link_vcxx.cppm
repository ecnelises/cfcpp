export module semantic_link_vcxx;
namespace detail {
extern "C++" {
template<class T> inline constexpr int item = 42;
}
} // namespace detail
export using detail::item;
