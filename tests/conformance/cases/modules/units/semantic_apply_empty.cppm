export module semantic_apply_empty;
export template<class... U>
concept Check = sizeof...(U) == 0;
export template<class... Ts>
concept Via = Check<Ts...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
