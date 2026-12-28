export module semantic_decltype_cv;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<const volatile decltype(u) *...>();
}
