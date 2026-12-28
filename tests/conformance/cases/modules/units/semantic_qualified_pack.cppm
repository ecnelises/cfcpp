export module semantic_qualified_pack;
export template<class T> struct Box {
  static constexpr int n = sizeof(T);
};
export template<class... Ts> constexpr int sum() {
  return (0 + ... + Box<Ts>::n);
}
