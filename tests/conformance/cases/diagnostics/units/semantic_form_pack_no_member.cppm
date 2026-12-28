export module semantic_form_pack_no_member;
export template<class... U, class T>
  requires requires(T t) { t.template run<typename U::type const *const...>(); }
int eval(T &x) {
  return 42;
}
