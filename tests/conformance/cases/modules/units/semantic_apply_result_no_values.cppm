export module semantic_apply_result_no_values;
export template<class F, int... N>
concept Check = sizeof...(N) == 0;
export template<class... Ts>
concept Via = requires(int x) {
  { x } -> Check<sizeof(Ts)...>;
};
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
