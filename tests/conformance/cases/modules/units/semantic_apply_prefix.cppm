export module semantic_apply_prefix;
export template<class F, class... U>
concept Check = sizeof(F) == 1 && sizeof...(U) == 2;
export template<class... Ts>
concept Via = Check<char, Ts...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
