export module semantic_expand_storage;
export template<class... Ts> struct List {
  static constexpr int size = sizeof...(Ts);
};
export template<class... Us> struct Store {
  List<Us *...> values;
};
