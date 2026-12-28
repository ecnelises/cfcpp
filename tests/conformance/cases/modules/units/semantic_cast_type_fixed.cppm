export module semantic_cast_type_fixed;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<int, decltype(static_cast<U &&>(u))...>();
}
