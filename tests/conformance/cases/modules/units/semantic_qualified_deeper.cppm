export module semantic_qualified_deeper;
export template<class... Ts> struct List {
  static constexpr int size = sizeof...(Ts);
};
export template<class... T> constexpr int sizes() {
  return (0 + ... + List<T, List<T...>>::size);
}
