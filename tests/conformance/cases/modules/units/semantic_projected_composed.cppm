export module semantic_projected_composed;
export template<int N>
concept Good = N > 0;
export template<class T, int N = 3, class U = T[N], class V = U[2]>
concept Via = Good<sizeof(V)>;
export template<class T>
  requires Good<24>
int choose(T t) {
  return 1;
}
export template<class T>
  requires(Via<int> && true)
int choose(T t) {
  return 42;
}
