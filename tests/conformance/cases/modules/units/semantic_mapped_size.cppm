export module semantic_mapped_size;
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
  requires(Via<int> && true)
int choose(T value_arg) {
  return 42;
}
