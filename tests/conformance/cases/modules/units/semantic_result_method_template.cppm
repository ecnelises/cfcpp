export module semantic_result_method_template;

export template <class T> struct Host {
  T data;
  template <class U> constexpr auto &pick(U &x) { return x.value; }
};
