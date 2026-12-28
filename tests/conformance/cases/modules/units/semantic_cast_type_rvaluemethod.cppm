export module semantic_cast_type_rvaluemethod;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(static_cast<U &&>(x.template get<U>()))...>();
}
