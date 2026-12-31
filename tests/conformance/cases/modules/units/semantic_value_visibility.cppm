export module semantic_value_visibility;

namespace Original {
template<class T> inline constexpr int weight = sizeof(T) + 38;
}
namespace Short = Original;
export namespace Client {
namespace Original {
template<class T> inline constexpr int weight = 7;
}
template<class T> constexpr int global() { return ::Original::weight<T>; }
template<class T> constexpr int local() { return Original::weight<T>; }
template<class T> constexpr int alias() { return Short::weight<T>; }
}
