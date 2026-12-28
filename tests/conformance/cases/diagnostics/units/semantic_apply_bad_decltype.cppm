export module semantic_apply_bad_decltype;
export template<class... U>
concept Check = (sizeof(U) + ... + 0) == 6;
export template<class... Ts>
concept Via = Check<decltype(static_cast<Ts>(1))...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
