export module semantic_form_pack_call_ref;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(x.template ref<U>())...>();
}
