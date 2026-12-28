export module semantic_query_value;
export template<int N = 4>
concept Valid = N != 0;
export template<class T>
  requires Valid<4>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Valid<> && true)
int choose(T value_arg) {
  return 42;
}
