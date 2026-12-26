export module semantic_fn_pack;

export template <class... Ts> constexpr auto sum_all(Ts... xs) {
  return (0 + ... + xs);
}

export template <class... Ts>
constexpr auto weighted(int k, const Ts &... xs) {
  return (0 + ... + (xs * k));
}

export template <class... Ts>
constexpr int offset(int k = 42, Ts... xs) {
  return (k + ... + xs);
}

export template <class... Ts> constexpr int count_args(Ts... xs) {
  return static_cast<int>(sizeof...(xs));
}

export constexpr auto vsum(auto... xs) { return (0 + ... + xs); }

#if __cplusplus >= 202603L
export template <class... Ts> constexpr auto pick_second(Ts... xs) {
  return xs...[1];
}
#endif
