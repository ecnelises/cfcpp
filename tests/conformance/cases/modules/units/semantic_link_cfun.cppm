export module semantic_link_cfun;
namespace detail {
extern "C" int item(int a) { return a; }
} // namespace detail
export using detail::item;
