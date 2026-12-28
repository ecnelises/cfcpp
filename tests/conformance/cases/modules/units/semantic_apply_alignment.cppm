export module semantic_apply_alignment;
export template<int... N>
concept Check = (N + ... + 0) == 6;
export template<class... Ts>
concept Via = Check<alignof(Ts)...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
