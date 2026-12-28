export module semantic_cast_eval_values;
export template<class T, class... U> int eval(T &x, U... u) {
  return (static_cast<U>(u) + ... + 0);
}
