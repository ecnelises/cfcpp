export module semantic_expand_indexed;
export template<class... Ts> struct List {
  static constexpr int size = sizeof...(Ts);
};
export template<class... Ts>
using Around = List<Ts...[0], Ts *..., Ts...[sizeof...(Ts) - 1]>;
