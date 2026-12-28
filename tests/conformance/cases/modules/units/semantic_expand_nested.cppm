export module semantic_expand_nested;
export template<class... Ts> struct List {
  static constexpr int size = sizeof...(Ts);
};
export template<class... Us> using Pointers = List<Us *...>;
export template<class... Us> using Rotate = List<List<Us, List<Us...>>...>;
