export module semantic_auto_nttp;

export enum class Tag { Lo = 10, Hi = 32 };

export template <auto N>
inline constexpr int as_int_v = static_cast<int>(N);

export template <auto N> inline constexpr auto identity_v = N;

export template <auto N> struct AutoHolder {
  static constexpr auto value = N;
};

export template <auto N = 42> struct AutoBox {
  static constexpr int value = static_cast<int>(N);
  constexpr int get() const { return static_cast<int>(N); }
};

export template <auto... Ns>
inline constexpr int auto_sum_v = (0 + ... + static_cast<int>(Ns));

export template <auto N> constexpr int add_auto(int x) {
  return x + static_cast<int>(N);
}

export template <class T> concept Wide = sizeof(T) >= 4;

export template <Wide auto N>
inline constexpr auto wide_val_v = N;

export template <Wide auto N> constexpr int wide_add(int x) {
  return x + static_cast<int>(N);
}
