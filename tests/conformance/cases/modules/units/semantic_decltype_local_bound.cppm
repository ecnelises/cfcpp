export module semantic_decltype_local_bound;
export template<class... U, class T>
  requires requires(T t) {
    t.template run<int[sizeof(t.template get<U>())]...>();
  }
int eval(T &x) {
  return 42;
}
