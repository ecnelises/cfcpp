export module semantic_apply_size_empty;
export template<int... N>
concept Check = (N + ... + 0) == 0;
export template<class... Ts>
concept Via = Check<sizeof(Ts)...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
