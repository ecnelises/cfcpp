export module semantic_cast_bad_arg;
export template<class... U, class T>
  requires requires(T t) {
    t.template run<decltype(static_cast<U &&>(t.template get<U>()))...>();
  }
int eval(T &x) {
  return 42;
}
