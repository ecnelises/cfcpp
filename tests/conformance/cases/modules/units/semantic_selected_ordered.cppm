export module semantic_selected_ordered;
template<class T> int f(T n) { return int(n) + 1; }
template<class T>
  requires(sizeof(T) > 1)
int f(T n) {
  return n + 2;
}
export inline int call(int n) { return f(n); }
