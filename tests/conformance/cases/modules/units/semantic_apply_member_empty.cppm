export module semantic_apply_member_empty;
export template<class... U>
concept Check = sizeof...(U) == 0;
export template<class... Ts>
concept Via = Check<typename Ts::type...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
