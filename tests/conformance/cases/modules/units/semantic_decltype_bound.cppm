export module semantic_decltype_bound;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<int[sizeof(u)]...>();
}
