export module semantic_func_templates;

export template <class T>
struct Pair {
  T first;
  T second;
};

export template <class T>
constexpr T add(T a, T b) {
  return a + b;
}

export template <class T>
constexpr T max_of(T a, T b) {
  return a > b ? a : b;
}

export template <class T, int Scale = 2>
constexpr T scale(T x) {
  return x * Scale;
}

export template <class T>
  requires (sizeof(T) >= 4)
constexpr T wide_id(T x) {
  return x;
}

export template <class T>
consteval T twice(T x) {
  return x + x;
}

export template <class T>
constexpr int byte_size(const T &) {
  return int(sizeof(T));
}

export template <class... Ts>
constexpr int pack_count() {
  return int(sizeof...(Ts));
}

export template <class T>
constexpr T pick(T a) {
  return a;
}

export template <class T>
constexpr T pick(T a, T b) {
  return a + b;
}

export constexpr int bump(int x) { return x + 10; }

export template <class T>
constexpr T bump(T x) {
  return x + 1;
}

export template <class T>
constexpr Pair<T> make_pair(T a, T b) {
  return {a, b};
}
