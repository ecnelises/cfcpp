export module semantic_concept_id;

export template <class T> concept Wide = sizeof(T) >= 4;

export template <class T> concept VeryWide = Wide<T> && sizeof(T) >= 8;

export template <class T> requires Wide<T>
constexpr int head_width(T) { return 1; }
export template <class U> requires VeryWide<U>
constexpr int head_width(U) { return 20; }

export template <class T>
constexpr int tail_width(T) requires VeryWide<T> { return 22; }
export template <class U>
constexpr int tail_width(U) requires Wide<U> { return 2; }

export template <class T> concept OtherWide = sizeof(T) >= 4;
export template <class T> requires Wide<T>
constexpr int unrelated(T) { return 1; }
export template <class T> requires OtherWide<T>
constexpr int unrelated(T) { return 2; }

export template <class T, int N> concept SizeAtLeast = sizeof(T) >= N;

export template <class T> inline constexpr bool is_wide_v = Wide<T>;

export template <class T>
  requires Wide<T>
struct WideBox {
  static_assert(SizeAtLeast<T, 4>);
  T v;
  constexpr T get() const { return v; }
};

export template <class T> requires VeryWide<T>
struct VeryWideBox { T value; };

export template <template <class U> requires Wide<U> class F>
using AcceptWide = F<long long>;
export template <template <class U> requires VeryWide<U> class F>
using AcceptVeryWide = F<long long>;

export template <class T> constexpr int pick_width(T) {
  if constexpr (VeryWide<T>)
    return 30;
  else if constexpr (Wide<T>)
    return 10;
  else
    return 2;
}
