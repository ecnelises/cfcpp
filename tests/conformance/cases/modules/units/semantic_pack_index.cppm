export module semantic_pack_index;

export template <unsigned long I, int... Ns>
inline constexpr int nth_v = Ns...[I];

export template <int... Ns> constexpr int first_plus_last() {
  return Ns...[0] + Ns...[sizeof...(Ns) - 1];
}

export template <int... Ns> struct FirstLast {
  static constexpr int first = Ns...[0];
  static constexpr int last = Ns...[sizeof...(Ns) - 1];
};

export template <unsigned long I, class... Ts> using At = Ts...[I];

export template <class... Ts> struct PairHead {
  using first = Ts...[0];
  using last = Ts...[sizeof...(Ts) - 1];
  Ts...[0] a;
  Ts...[sizeof...(Ts) - 1] b;
};

export template <class... Ts> constexpr Ts...[0] head_copy(Ts...[0] x) {
  return x;
}
