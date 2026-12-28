export module semantic_decltype_bad_lvalue;
export template<class... U, class T>
  requires requires(T t) { t.template run<decltype((t)) *>(); }
int eval(T &x) {
  return 42;
}
