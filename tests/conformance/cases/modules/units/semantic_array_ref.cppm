export module semantic_array_ref;

export template <class T, int N> using ArrRef = const T (&)[N];
export template <class T, int N> using ArrPtr = const T (*)[N];

export template <class T, int N> constexpr T sum_arr(const T (&a)[N]) {
  T total = 0;
  for (int i = 0; i < N; ++i)
    total += a[i];
  return total;
}

export template <class T, int N> constexpr void add_arr(T (&a)[N], T delta) {
  for (int i = 0; i < N; ++i)
    a[i] += delta;
}

export template <class T, int N> constexpr T at_ptr(const T (*p)[N], int i) {
  return (*p)[i];
}

export template <class T, int N> struct ArrHelper {
  constexpr T first_plus_last(const T (&a)[N]) const { return a[0] + a[N - 1]; }
};
