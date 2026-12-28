export module semantic_kind_match_cv;
export template<class... U, class T>
  requires requires(T t) { t.template run<U *const * ...>(); }
int eval(T &x) {
  return x.template run<U *const *...>();
}
