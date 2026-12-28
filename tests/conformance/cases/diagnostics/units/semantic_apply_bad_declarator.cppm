export module semantic_apply_bad_declarator;
export template<class... U>
concept Check = sizeof...(U) == 2;
export template<class... Ts>
concept Via = Check<decltype(static_cast<Ts>(1)) *...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
