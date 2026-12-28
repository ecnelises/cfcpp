export module semantic_form_pack_void_array;
export template<class... U, class T>
  requires requires(T t) { t.template run<U[2]...>(); }
int eval(T &x) {
  return 42;
}
