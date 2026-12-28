export module semantic_apply_bad_extent;
export template<class... U>
concept Check = sizeof...(U) == 2;
export template<int... Ts>
concept Via = Check<int[Ts]...>;
export template<int... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
