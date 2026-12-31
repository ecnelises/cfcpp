export module semantic_result_lambda_const;

export template <class T> int read(T &t) {
  return [](T &x) -> const auto & { return x; }(t);
}
