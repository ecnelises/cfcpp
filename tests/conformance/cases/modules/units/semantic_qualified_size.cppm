export module semantic_qualified_size;
export template<class... Ts> struct List {
  static constexpr int size = sizeof...(Ts);
};
export template<class... Us> constexpr int count() {
  return List<Us *...>::size;
}
