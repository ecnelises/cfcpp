export module semantic_apply_bad_member;
export template<class T> struct Box {
  using type = T;
};
export template<class... U>
concept Check = (sizeof(U) + ... + 0) == 6;
export template<class... Ts>
concept Via = Check<typename Ts::type...>;
export template<class... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
