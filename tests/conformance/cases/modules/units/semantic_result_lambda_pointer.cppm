export module semantic_result_lambda_pointer;

export template <class T> int read(T &t) {
  return *[](T &x) -> auto * { return &x; }(t);
}
