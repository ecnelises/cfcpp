export module semantic_cast_eval_empty;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.accept(42, static_cast<U &&>(u)...);
}
