export module semantic_apply_arithmetic;
export template<int... N>
concept Check = (N + ... + 0) == 6;
export template<int... Ts>
concept Via = Check<(Ts * 2)...>;
export template<int... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
