export module semantic_decltype;

export template <auto N> using ValType = decltype(N);

export template <auto A, auto B> using SumType = decltype(A + B);

export template <auto N> struct AutoWrap {
  using type = decltype(N);
  decltype(N) value = N;
  static constexpr decltype(N) k = N;
  constexpr decltype(N) get() const { return value; }
};

export template <auto A, auto B> constexpr auto sum_auto() -> decltype(A + B) {
  return A + B;
}

export template <auto A, auto B>
inline constexpr decltype(A + B) sum_var = A + B;
