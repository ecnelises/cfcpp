export module semantic_var_spec;

export enum class Tag { Other, Int };

export struct Pair {
  unsigned long a;
  unsigned long b;
};

export template <class T> constexpr int kind_v = 1;
template <> constexpr int kind_v<int> = 42;
template <> constexpr int kind_v<char> = 7;

export template <int N> inline constexpr int step_v = N * 2;
template <> inline constexpr int step_v<0> = 42;

export template <class T> constexpr Tag tag_v = Tag::Other;
template <> constexpr Tag tag_v<int> = Tag::Int;

export template <class T> constexpr double scale_v = 1.0;
template <> constexpr double scale_v<int> = 2.5;

export template <class T>
inline constexpr Pair pair_v = {sizeof(T), alignof(T)};
template <> inline constexpr Pair pair_v<int> = {20, 22};

export template <class T>
constexpr unsigned long dims_v[2] = {sizeof(T), alignof(T)};

export template <class T> constexpr T *null_ptr_v = nullptr;
