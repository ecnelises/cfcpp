export module semantic_decltype_local_zerowidth;
export template<class... U, class T>
  requires requires(T t) {
    t.template run<decltype(t.template get<U>()) *...>();
  }
int eval(T &x) {
  return 42;
}
