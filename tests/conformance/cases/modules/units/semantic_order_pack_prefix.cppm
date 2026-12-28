export module semantic_order_pack_prefix;
export template<class... Us>
concept Many = sizeof...(Us) > 0;
export template<class... Ts>
concept Via = Many<int, Ts...>;
export template<class T>
  requires Many<int, char>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<char> && true)
int choose(T value_arg) {
  return 42;
}
