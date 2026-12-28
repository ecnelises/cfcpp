export module semantic_order_pack_bad_values;
export template<int... N>
concept Many = sizeof...(N) > 0;
export template<int... V>
concept Via = Many<(V + 1)...>;
export template<class T>
  requires Many<2, 3>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<1, 3> && true)
int choose(T value_arg) {
  return 42;
}
