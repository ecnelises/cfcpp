export module semantic_mapped_cast;
export template<int V>
concept Positive = V > 0;
export template<class T>
concept Via = Positive<T(5)>;
export template<class T>
  requires Positive<5>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<long> && true)
int choose(T value_arg) {
  return 42;
}
