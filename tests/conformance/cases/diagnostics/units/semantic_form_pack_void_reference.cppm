export module semantic_form_pack_void_reference;
export template<class... U, class T>
  requires requires(T t) { t.template run<const volatile U & ...>(); }
int eval(T &x) {
  return 42;
}
