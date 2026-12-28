export module semantic_cast_eval_castonly;
export template<class T, class... U> int eval(T &x, U... u) {
  return (static_cast<U>(14) + ... + 0);
}
