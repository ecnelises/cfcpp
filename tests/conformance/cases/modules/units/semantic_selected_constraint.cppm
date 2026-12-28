export module semantic_selected_constraint;
template<class T> int f(T n) { return int(n) + 2; }
export inline int call(int n) { return f(n); }
template<class T>
  requires(sizeof(T) > 1)
int f(T n) {
  return 1;
}
