export module semantic_apply_result_kind;
export template<int... N>
concept All = (N + ... + 0) > 0;
export template<class F, int... N>
concept Check = (N + ... + 0) == 6;
export template<class... Ts>
concept Via = requires(int x) {
  { x } -> Check<sizeof(Ts)...>;
};
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
