export module semantic_apply_size_count;
export template<int... N>
concept Check = (N + ... + 0) == 6;
export template<class... Ts>
concept Via = Check<(sizeof(Ts) + sizeof...(Ts) - 2)...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
