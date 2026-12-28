export module semantic_form_pack_indirect;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<U *const *...>();
}
