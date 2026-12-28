export module semantic_decltype_val;
export template<int N> struct Cell {};
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<Cell<sizeof(u)>...>();
}
