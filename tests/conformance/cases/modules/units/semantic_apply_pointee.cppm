export module semantic_apply_pointee;
export template<class... U>
concept Check = sizeof...(U) == 2;
export template<class... Ts>
concept Via = Check<const Ts *...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
