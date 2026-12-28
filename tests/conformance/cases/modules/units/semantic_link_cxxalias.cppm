export module semantic_link_cxxalias;
namespace detail {
extern "C++" {
struct Hidden {
  int x;
};
}
using item = Hidden;
} // namespace detail
export using detail::item;
