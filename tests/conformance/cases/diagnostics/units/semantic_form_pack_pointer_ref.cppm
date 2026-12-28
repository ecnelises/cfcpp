export module semantic_form_pack_pointer_ref;
export template<class... U, class T>
  requires requires(T t) { t.template run<U * *...>(); }
int eval(T &x) {
  return 42;
}
