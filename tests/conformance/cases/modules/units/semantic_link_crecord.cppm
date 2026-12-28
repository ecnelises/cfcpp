export module semantic_link_crecord;
namespace detail {
extern "C++" {
template<class T> struct item {
  T x;
};
}
} // namespace detail
export using detail::item;
