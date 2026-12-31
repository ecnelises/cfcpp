export module semantic_value_expansion;

export template<class... Ts> inline constexpr int count = sizeof...(Ts);
export template<int... Ns> inline constexpr int total = (0 + ... + Ns);
export template<int N> inline constexpr int next_value = N + 1;
export template<class... Ts> constexpr int arity() { return count<Ts...>; }
export template<int... Ns> constexpr int sum() { return total<Ns...>; }
export template<int N> constexpr int twice() {
  return next_value<next_value<N>>;
}
