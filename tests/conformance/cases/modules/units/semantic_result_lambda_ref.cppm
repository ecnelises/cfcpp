export module semantic_result_lambda_ref;

export template <class T> int bump(T &t) {
  return [](T &x) -> auto & { return x; }(t) += 2;
}
