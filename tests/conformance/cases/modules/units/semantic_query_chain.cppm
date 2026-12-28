export module semantic_query_chain;
export template<class U = int, int N = sizeof(U)>
concept Valid = N != 0;
export template<class T>
  requires Valid<int, 4>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Valid<> && true)
int choose(T value_arg) {
  return 42;
}
