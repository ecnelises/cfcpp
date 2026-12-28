export module semantic_apply_bad_value_fold;
export template<int I, int... N>
concept Check = I > 0 && sizeof...(N) == 2;
export template<int... Ts>
concept Via = (Check<Ts, Ts...> && ...);
export template<int... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
