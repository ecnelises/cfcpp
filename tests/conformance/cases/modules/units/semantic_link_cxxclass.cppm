export module semantic_link_cxxclass;
namespace detail {
extern "C++" {
struct item {
  int v;
};
}
} // namespace detail
export using detail::item;
