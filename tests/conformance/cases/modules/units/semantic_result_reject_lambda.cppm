export module semantic_result_reject_lambda;

export template <class T> decltype(auto) get(T &x) {
  return [](auto &v) -> const auto & { return v; }(x);
}
