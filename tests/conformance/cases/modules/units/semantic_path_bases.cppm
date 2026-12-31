export module semantic_path_bases;

export template <class T> constexpr int sum(T &obj) {
  return obj.A::n + obj.B::n;
}
