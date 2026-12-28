export module semantic_query_condition;
export template<int N>
concept Positive = N > 0;
export template<class T>
concept Via = Positive < sizeof(int) == 4 ? sizeof(T) : 12 > ;
export template<class T>
  requires Positive<1>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<char> && true)
int choose(T value_arg) {
  return 42;
}
