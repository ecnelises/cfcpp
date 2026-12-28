export module semantic_cast_eval_size;
export template<class T, class... U> int eval(T &x, U... u) {
  return (sizeof(static_cast<U &&>(u)) + ... + 35);
}
