export module semantic_mapped_bad_other;
export template<int V>
concept Positive = V > 0;
export template<class T>
concept Via = Positive<sizeof(T)>;
export template<class T>
  requires Positive<4>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<double> && true)
int choose(T value_arg) {
  return 42;
}
