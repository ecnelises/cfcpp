export module semantic_cast_eval_const;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.accept(static_cast<const U &>(u)...);
}
