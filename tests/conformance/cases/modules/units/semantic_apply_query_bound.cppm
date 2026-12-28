export module semantic_apply_query_bound;
export template<class... U>
concept Check = sizeof...(U) == 2;
export template<class... Ts>
concept Via = Check<int[sizeof(Ts)]...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
