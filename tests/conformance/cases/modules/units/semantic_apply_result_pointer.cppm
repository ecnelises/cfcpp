export module semantic_apply_result_pointer;
export template<class R, class... U>
concept Check = sizeof...(U) == 2 && sizeof(R) == 4;
export template<class... Ts>
concept Via = requires(int x) {
  { x } -> Check<Ts * ...>;
};
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
