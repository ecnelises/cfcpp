export module semantic_qualified_defaulted;
export template<class T = int> struct Size {
  static constexpr int v = sizeof(T);
};
export template<class T> constexpr int count() {
  return Size<>::v + Size<T>::v;
}
