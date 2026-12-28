export module semantic_order_pack_bad_sizes;
export template<int... Vs>
concept Many = ((Vs > 0) && ...);
export template<class... Ts>
concept Via = Many<sizeof(Ts)...>;
export template<class T>
  requires Many<4, 2>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int, char> && true)
int choose(T value_arg) {
  return 42;
}
