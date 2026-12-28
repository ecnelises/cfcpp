export module semantic_link_cxxobj;
namespace detail {
extern "C++" {
inline constexpr int item = 42;
}
} // namespace detail
export using detail::item;
