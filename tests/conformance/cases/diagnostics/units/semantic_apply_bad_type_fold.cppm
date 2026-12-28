export module semantic_apply_bad_type_fold;
export template<class T, class... U>
concept Check = sizeof...(U) == 2;
export template<class... Ts>
concept Via = (Check<Ts, Ts...> && ...);
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
