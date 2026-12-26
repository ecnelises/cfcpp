export module semantic_static_assert;

export template <class T, int N>
struct AlignedBuf {
  static_assert(N > 0, "size must be positive");
  static_assert(sizeof(T) >= 1);
  T data[N];
  constexpr T get(int i) const { return data[i]; }
};

template <class T, int N>
struct AlignedBuf<T *, N> {
  static_assert(N >= 2, "pointer buffer needs at least 2 slots");
  T *ptrs[N];
  static constexpr int capacity = N;
};
