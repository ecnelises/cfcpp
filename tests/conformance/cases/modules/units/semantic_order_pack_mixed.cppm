export module semantic_order_pack_mixed;
export template<int... Vs>
concept Many = ((Vs > 0) && ...);
export template<class... Ts>
concept Via = Many<sizeof(Ts)...>;
export template<class T>
  requires Many<4, sizeof(T)>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int, T> && true)
int choose(T value_arg) {
  return 42;
}
