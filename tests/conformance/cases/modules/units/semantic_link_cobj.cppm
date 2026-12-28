export module semantic_link_cobj;
namespace detail {
extern "C" {
int item = 42;
}
} // namespace detail
export using detail::item;
