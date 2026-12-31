export module semantic_result_lambda_generic;

export template <class T> void update(T &t) {
  [](auto &x) -> auto && { return x; }(t) += 2;
}
