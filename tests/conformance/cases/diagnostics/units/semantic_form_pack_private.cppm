export module semantic_form_pack_private;
export template<class... U, class T>
  requires requires(T t) {
    t.template run<decltype(t.template leaf<U>())...>();
  }
int eval(T &x) {
  return 42;
}
