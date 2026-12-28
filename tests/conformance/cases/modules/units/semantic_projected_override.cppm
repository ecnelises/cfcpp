export module semantic_projected_override;
export template<int N>
concept Good = N > 0;
export template<class T, int N = 3, class U = T[N]>
concept Via = Good<sizeof(U)>;
export template<class T>
  requires Good<16>
int choose(T t) {
  return 1;
}
export template<class T>
  requires(Via<int, 4> && true)
int choose(T t) {
  return 42;
}
