export module semantic_apply_bad_repeat;
export template<class... U>
concept Check = sizeof...(U) == 4;
export template<class... Ts>
concept Via = Check<Ts..., Ts...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
