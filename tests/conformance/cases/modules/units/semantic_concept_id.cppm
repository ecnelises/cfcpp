export module semantic_concept_id;

export template <class T> concept Wide = sizeof(T) >= 4;

export template <class T> concept VeryWide = Wide<T> && sizeof(T) >= 8;

export template <class T, int N> concept SizeAtLeast = sizeof(T) >= N;

export template <class T> inline constexpr bool is_wide_v = Wide<T>;

export template <class T>
  requires Wide<T>
struct WideBox {
  static_assert(SizeAtLeast<T, 4>);
  T v;
  constexpr T get() const { return v; }
};

export template <class T> constexpr int pick_width(T) {
  if constexpr (VeryWide<T>)
    return 30;
  else if constexpr (Wide<T>)
    return 10;
  else
    return 2;
}
