export module semantic_kind_literal;
export template<int... N, class T>
  requires requires(T t) { t.template run<42>(); }
int eval(T &x) {
  return 42;
}
