export module semantic_decltype_prefix;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<int, decltype(u) *...>();
}
