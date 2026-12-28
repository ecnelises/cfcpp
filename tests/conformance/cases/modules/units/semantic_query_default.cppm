export module semantic_query_default;
export template<int V>
concept Positive = V > 0;
export template<class T = int>
concept Via = Positive<sizeof(T)>;
export template<class T>
  requires Positive<4>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<> && true)
int choose(T value_arg) {
  return 42;
}
