export module semantic_link_ctype;
namespace detail {
extern "C++" {
enum class item { answer = 42 };
}
} // namespace detail
export using detail::item;
