export module semantic_expand_deduce;
export template<class... Ts> struct List {
  static constexpr int size = sizeof...(Ts);
};
export template<class... Us> using Pointers = List<Us *...>;
