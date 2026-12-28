export module semantic_query_bad_scalar;
export template<int N>
concept Positive = N > 0;
export template<class T>
concept Via = Positive<sizeof(int)>;
export template<class T>
  requires Positive<5>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int> && true)
int choose(T value_arg) {
  return 42;
}
