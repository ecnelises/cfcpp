export module semantic_kind_match_literal;
export template<int... N, class T>
  requires requires(T t) { t.template run<42>(); }
int eval(T &x) {
  return x.template run<42>();
}
