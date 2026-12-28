export module semantic_order_pack_pointer;
export template<class... Us>
concept Many = sizeof...(Us) > 0;
export template<class... Ts>
concept Via = Many<Ts *...>;
export template<class T>
  requires Many<int *, char *>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int, char> && true)
int choose(T value_arg) {
  return 42;
}
