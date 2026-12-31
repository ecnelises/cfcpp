export module semantic_result_qualified;

export template <class T> constexpr const auto &as_const_ref(T &obj) {
  return obj;
}
