export module semantic_using_template;
namespace detail {
export template<class T> int pick(T) { return 42; }
} // namespace detail
export namespace API {
using detail::pick;
}
namespace detail {
template<class T> int pick(T *) { return 0; }
} // namespace detail
