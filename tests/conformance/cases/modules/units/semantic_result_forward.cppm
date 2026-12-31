export module semantic_result_forward;

export template <class T> constexpr auto &&relay(T &&t) {
  return static_cast<T &&>(t);
}
