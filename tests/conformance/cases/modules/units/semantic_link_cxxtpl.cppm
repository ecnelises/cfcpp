export module semantic_link_cxxtpl;
namespace detail {
extern "C++" {
template<class U> int item(U a) { return a; }
}
} // namespace detail
export using detail::item;
