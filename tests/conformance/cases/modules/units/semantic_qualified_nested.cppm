export module semantic_qualified_nested;
export template<class T> struct Box {
  static constexpr int n = sizeof(T);
};
export template<class T> struct Wrap {
  using Inner = Box<T>;
};
export template<class T> constexpr int count() { return Wrap<T>::Inner::n; }
