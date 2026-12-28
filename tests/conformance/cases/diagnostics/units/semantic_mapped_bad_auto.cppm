export module semantic_mapped_bad_auto;
export template<auto N>
concept Good = N > 0;
export template<class T>
concept Via = Good<sizeof(T)>;
export template<class T>
  requires Good<int(sizeof(int))>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int> && true)
int choose(T value_arg) {
  return 42;
}
