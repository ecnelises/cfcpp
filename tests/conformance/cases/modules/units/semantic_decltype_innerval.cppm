export module semantic_decltype_innerval;
export template<class... Ts> struct Seq {};
export template<int N> struct Cell {};
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<Seq<Cell<sizeof(u)>...>>();
}
