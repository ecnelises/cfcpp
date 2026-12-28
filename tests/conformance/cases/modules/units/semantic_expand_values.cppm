export module semantic_expand_values;
export template<long... Ns> struct Values {
  static constexpr int size = sizeof...(Ns);
};
export template<int... Ns> using Shift = Values<7, (Ns + 1)..., 9>;
