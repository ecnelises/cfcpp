export module semantic_query_wrapped;
export template<class U = short>
concept Valid = sizeof(U) > 0;
export template<class T>
concept Wrapper = Valid<>;
export template<class T>
  requires Valid<short>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Wrapper<T> && true)
int choose(T value_arg) {
  return 42;
}
