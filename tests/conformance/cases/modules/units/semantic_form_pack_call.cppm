export module semantic_form_pack_call;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(x.template leaf<U>())...>();
}
