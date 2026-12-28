export module semantic_decltype_boundtype;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<int[sizeof(decltype(u))]...>();
}
