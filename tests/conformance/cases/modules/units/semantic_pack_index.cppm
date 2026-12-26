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
