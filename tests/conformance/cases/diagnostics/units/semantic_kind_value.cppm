export module semantic_kind_value;
export template<int... N, class T>
  requires requires(T t) { t.template run<N...>(); }
int eval(T &x) {
  return 42;
}
