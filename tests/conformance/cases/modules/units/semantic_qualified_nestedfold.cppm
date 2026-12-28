export module semantic_qualified_nestedfold;
export template<class... Ts> constexpr bool small() {
  return ((sizeof(Ts) < 8) && ...);
}
