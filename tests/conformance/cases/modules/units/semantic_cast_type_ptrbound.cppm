export module semantic_cast_type_ptrbound;
export template<class T, class... U> int eval(T &x, U... u) {
  return x
      .template run<decltype(static_cast<int (*)[sizeof(u)]>(nullptr))...>();
}
