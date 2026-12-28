export module semantic_mapped_mixed;
export template<class T, int N>
concept Positive = N > 0;
export template<class T, class U>
concept Via = Positive<T, sizeof(U)>;
export template<class T>
  requires Positive<T, 4>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<T, int> && true)
int choose(T value_arg) {
  return 42;
}
