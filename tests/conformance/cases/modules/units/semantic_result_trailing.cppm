export module semantic_result_trailing;

export template <class T> constexpr auto select(T &obj) -> auto & {
  return obj.value;
}
