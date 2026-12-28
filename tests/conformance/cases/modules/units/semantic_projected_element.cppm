export module semantic_projected_element;
export template<int N>
concept Good = N > 0;
export template<class T, int N = 3, class U = T[N]>
concept Via = Good<sizeof(U)>;
export template<class T>
  requires Good<3>
int choose(T t) {
  return 1;
}
export template<class T>
  requires(Via<bool> && true)
int choose(T t) {
  return 42;
}
