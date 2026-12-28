export module semantic_form_pack_qualified_member;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<typename U::type const *const...>();
}
