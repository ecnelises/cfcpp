export module semantic_link_concept;
namespace detail {
extern "C++" {
template<class T>
concept item = sizeof(T) == 4;
}
} // namespace detail
export using detail::item;
