export module semantic_decltype_local_one;
export template<class T>
  requires requires(T t) { t.template run<decltype(t) *>(); }
int eval(T &x) {
  return 42;
}
