export module semantic_query_unsigned;
export template<auto N>
concept Good = N > 0;
export template<class T>
concept Via = Good<sizeof(T)>;
export template<class T>
  requires Good<sizeof(unsigned char)>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<unsigned char> && true)
int choose(T value_arg) {
  return 42;
}
