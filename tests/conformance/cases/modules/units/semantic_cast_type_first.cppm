export module semantic_cast_type_first;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(static_cast<U &&>(u))..., int>();
}
