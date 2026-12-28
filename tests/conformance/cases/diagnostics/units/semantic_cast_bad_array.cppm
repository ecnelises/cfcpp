export module semantic_cast_bad_array;
export template<class... U, class T>
  requires requires(T t) {
    t.template run<decltype(static_cast<U[2]>(t))...>();
  }
int eval(T &x) {
  return 42;
}
