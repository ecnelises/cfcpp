export module semantic_query_types;
export template<class... Ts>
concept Valid = sizeof...(Ts) == 0;
export template<class T>
concept Via = Valid<>;
export template<class T>
  requires Valid<>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<T> && true)
int choose(T value_arg) {
  return 42;
}
