export module semantic_apply_inner;
export template<class... U> struct Box {};
export template<class... U>
concept Check = sizeof...(U) == 1;
export template<class... Ts>
concept Via = Check<Box<Ts...>>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
