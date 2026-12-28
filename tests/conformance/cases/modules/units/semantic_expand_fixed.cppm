export module semantic_expand_fixed;
export template<class... Ts> struct List {
  static constexpr int size = sizeof...(Ts);
};
export template<class T> using Fixed = List<T, T *, int>;
export template<class T> using Empty = List<>;
