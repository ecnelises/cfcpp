export module semantic_projected_value_default;
export template<int N>
concept Good = N > 0;
export template<class T, int N = 3, class U = T[N], int M = sizeof(U)>
concept Via = Good<M>;
export template<class T>
  requires Good<12>
int choose(T t) {
  return 1;
}
export template<class T>
  requires(Via<int> && true)
int choose(T t) {
  return 42;
}
