export module semantic_form_pack_const_reference;
export template<class T, class... U> int eval(T &x, const U &...u) {
  return x.template run<decltype(u)...>();
}
