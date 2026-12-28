export module semantic_cast_bad_missing;
export template<class... U, class T>
  requires requires(T t) {
    t.template run<decltype(static_cast<decltype(t.template get<U>()) &&>(
        t))...>();
  }
int eval(T &x) {
  return 42;
}
