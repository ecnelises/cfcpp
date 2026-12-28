export module semantic_apply_bad_const;
export template<class... U>
concept Check = (sizeof(U) + ... + 0) == 6;
export template<class... Ts>
concept Via = Check<const Ts...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
