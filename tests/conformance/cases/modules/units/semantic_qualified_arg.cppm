export module semantic_qualified_arg;
export template<class T> struct Box {
  static constexpr int n = sizeof(T);
};
export template<class... Us> constexpr int add(Us... v) {
  return (0 + ... + v);
}
export template<class... T> constexpr int sum() { return add(Box<T>::n...); }
