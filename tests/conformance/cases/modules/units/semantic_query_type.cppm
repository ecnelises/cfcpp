export module semantic_query_type;
export template<class U = int>
concept Valid = sizeof(U) > 0;
export template<class T>
  requires Valid<int>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Valid<> && true)
int choose(T value_arg) {
  return 42;
}
