export module semantic_ordinary_overload;
export template<class T> int pick(T) { return 1; }
export template<class T>
  requires(sizeof(T) == 4)
int pick(T x) {
  return x + 2;
}
