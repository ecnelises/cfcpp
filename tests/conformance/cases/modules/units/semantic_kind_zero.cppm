export module semantic_kind_zero;
export template<class... U, class T> int eval(T &x) {
  return x.template run<U...>();
}
