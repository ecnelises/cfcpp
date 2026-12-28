export module semantic_decltype_local_inside;
export template<class... V> struct Seq {};
export template<class... U, class T>
  requires requires(T t) {
    t.template run<Seq<decltype(t.template get<U>()) *...>>();
  }
int eval(T &x) {
  return 42;
}
