export module semantic_decltype_local_arrref;
export template<class... U, class T>
  requires requires(T t) {
    t.template run<decltype(t.template get<U>())[2]...>();
  }
int eval(T &x) {
  return 42;
}
