export module semantic_decltype_together;
export template<class... Ts> struct Seq {};
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<Seq<U, decltype(u), decltype((u))>...>();
}
