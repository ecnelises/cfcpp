export module semantic_kind_rref;
export template<class... U, class T>
  requires requires(T t) { t.template run<U && ...>(); }
int eval(T &x) {
  return 42;
}
