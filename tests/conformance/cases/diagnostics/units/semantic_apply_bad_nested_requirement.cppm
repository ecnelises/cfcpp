export module semantic_apply_bad_nested_requirement;
export template<class... U>
concept Check = sizeof...(U) == 2;
export template<class... Ts>
concept Via = requires { requires Check<Ts...>; };
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
