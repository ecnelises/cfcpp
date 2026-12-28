export module semantic_kind_match_rref;
export template<class... U, class T>
  requires requires(T t) { t.template run<U && ...>(); }
int eval(T &x) {
  return x.template run<U &&...>();
}
