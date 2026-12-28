export module semantic_kind_match_more;
export template<int... N, class T>
  requires requires(T t) { t.template run<(N + 1)...>(); }
int eval(T &x) {
  return x.template run<(N + 1)...>();
}
