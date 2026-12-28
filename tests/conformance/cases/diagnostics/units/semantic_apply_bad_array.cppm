export module semantic_apply_bad_array;
export template<class... U>
concept Check = (sizeof(U) + ... + 0) == 12;
export template<class... Ts>
concept Via = Check<Ts[2]...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
