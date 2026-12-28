export module semantic_cast_eval_voids;
export template<class T, class... U> int eval(T &x, U... u) {
  return (static_cast<void>(u), ..., 42);
}
