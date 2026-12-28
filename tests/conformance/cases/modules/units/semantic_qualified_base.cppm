export module semantic_qualified_base;
export template<class T> struct Base {
  static constexpr int n = sizeof(T);
};
export template<class T> struct Child : Base<T> {};
export template<class T> constexpr int count() { return Child<T>::n; }
