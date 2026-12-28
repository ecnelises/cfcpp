export module semantic_form_pack_arithmetic;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(u + 1)...>();
}
