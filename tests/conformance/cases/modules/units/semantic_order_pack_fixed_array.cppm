export module semantic_order_pack_fixed_array;
export template<int N>
concept Positive = N > 0;
export template<class T>
concept Via = Positive<sizeof(T)>;
export template<class T>
  requires Positive<12>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int[3]> && true)
int choose(T value_arg) {
  return 42;
}
