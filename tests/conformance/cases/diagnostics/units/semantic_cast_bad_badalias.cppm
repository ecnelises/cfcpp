export module semantic_cast_bad_badalias;
export template<class T> using Ptr = T *;
export template<class... U, class T>
  requires requires(T t) {
    t.template run<decltype(static_cast<Ptr<U>>(nullptr))...>();
  }
int eval(T &x) {
  return 42;
}
