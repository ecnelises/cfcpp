export module semantic_var_templates;

export template <class T> inline constexpr unsigned long byte_size_v = sizeof(T);

export template <class T, int N = 1>
inline constexpr unsigned long scaled_v = sizeof(T) * N;

export template <class... Ts>
inline constexpr unsigned long arity_v = sizeof...(Ts);

export template <int N>
  requires(N > 0)
constexpr int pos_v = N + 10;

export template <int N> constexpr int doubled_v = N * 2;
