export module semantic_mapped_alias_pack;
export template<int... Vs> struct Pack {};
export template<class... Ts> using Via = Pack<sizeof(Ts)...>;
export template<class U>
concept Good = sizeof(U) > 0;
export template<class T>
  requires Good<Pack<4, 1>>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Good<Via<int, char>> && true)
int choose(T value_arg) {
  return 42;
}
