export module semantic_query_bad_alignment;
export template<auto N>
concept Good = N > 0;
export template<class T>
concept Via = Good<alignof(T)>;
export template<class T>
  requires Good<alignof(short)>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int> && true)
int choose(T value_arg) {
  return 42;
}
