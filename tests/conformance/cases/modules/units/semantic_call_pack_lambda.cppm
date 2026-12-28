export module semantic_call_pack_lambda;
export template<class T, class... U> int eval(T &x, U... u) {
  return [&x]() { return x.template run<U...>(); }();
}
