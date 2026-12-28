export module semantic_projected_alignment;
export template<int N>
concept Good = N > 0;
export template<class T, int N = 3, class U = T[N]>
concept Via = Good<alignof(U)>;
export template<class T>
  requires Good<4>
int choose(T t) {
  return 1;
}
export template<class T>
  requires(Via<int> && true)
int choose(T t) {
  return 42;
}
