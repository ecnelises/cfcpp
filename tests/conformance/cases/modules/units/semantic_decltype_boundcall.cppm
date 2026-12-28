export module semantic_decltype_boundcall;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(u)[sizeof(u)]...>();
}
