export module semantic_apply_bad_result_local;
export template<class R, int... N>
concept Check = (N + ... + 0) == 14 && sizeof(R) == 4;
export template<class... Ts>
concept Via = requires(int x) {
  { x } -> Check<(sizeof(Ts) + sizeof(x))...>;
};
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
