export module semantic_result_member;

export template <class T> struct Holder {
  T data;
  constexpr auto &get() { return data; }
  constexpr const auto &get() const { return data; }
};
