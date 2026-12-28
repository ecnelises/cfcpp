export module semantic_query_values;
export template<int... Ns>
concept Valid = sizeof...(Ns) == 0;
export template<class T>
concept Via = Valid<>;
export template<class T>
  requires Valid<>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int> && true)
int choose(T value_arg) {
  return 42;
}
