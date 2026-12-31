export module semantic_result_lambda_local;

export template <class T> void bump(T &t) {
  auto f = [](T &x) -> auto & { return x; };
  ++f(t);
  ++f(t);
}
