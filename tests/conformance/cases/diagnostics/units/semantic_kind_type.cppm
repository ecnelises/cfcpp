export module semantic_kind_type;
export template<class... U, class T>
  requires requires(T t) { t.template run<U...>(); }
int eval(T &x) {
  return 42;
}
