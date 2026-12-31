export module semantic_construct_args;

export template<class T, class... A> constexpr T make_value(A... a) {
  return T(a...);
}
export template<class T, class U> constexpr T integer(U value) {
  return T{value};
}
export template<class T> constexpr int zero() { return T{} + T(); }
export template<class T> constexpr int pair_sum(int x) {
  return T(x, 2).sum();
}
export template<class T> constexpr void discard(T x) {
  void(x + 1);
  void();
}
