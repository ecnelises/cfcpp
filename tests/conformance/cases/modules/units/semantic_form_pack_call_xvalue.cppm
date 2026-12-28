export module semantic_form_pack_call_xvalue;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(x.template move<U>())...>();
}
