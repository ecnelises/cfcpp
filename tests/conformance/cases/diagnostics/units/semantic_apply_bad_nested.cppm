export module semantic_apply_bad_nested;
export template<class... U> struct Box {};
export template<class... U>
concept Check = sizeof...(U) == 2;
export template<class... Ts>
concept Via = Check<Box<Ts, Ts...>...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
