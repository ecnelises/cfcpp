export module semantic_mapped_default_chain;
export template<int N>
concept Positive = N > 0;
export template<class T, class U = T, int N = sizeof(U)>
concept Via = Positive<N + sizeof(U)>;
export template<class T>
  requires Positive<8>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int> && true)
int choose(T value_arg) {
  return 42;
}
