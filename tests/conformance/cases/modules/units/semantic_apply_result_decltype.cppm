export module semantic_apply_result_decltype;
export template<class R, class... U>
concept Check = sizeof...(U) == 2 && sizeof(R) == 4;
export template<class... Ts>
concept Via = requires(int x) {
  { x } -> Check<decltype(static_cast<Ts>(x))...>;
};
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
