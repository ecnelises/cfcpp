export module semantic_kind_match_array;
export template<class... U, class T>
  requires requires(T t) { t.template run<U[2]...>(); }
int eval(T &x) {
  return x.template run<U[2]...>();
}
