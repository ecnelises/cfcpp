export module semantic_order_pack_array;
export template<class... Us>
concept Many = sizeof...(Us) > 0;
export template<class... Ts>
concept Via = Many<Ts[2]...>;
export template<class T>
  requires Many<int[2], char[2]>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int, char> && true)
int choose(T value_arg) {
  return 42;
}
