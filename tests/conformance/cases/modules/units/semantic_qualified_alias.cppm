export module semantic_qualified_alias;
export template<class T> struct Box {
  static constexpr int n = sizeof(T);
};
export template<class T> using Ptr = Box<T *>;
export template<class T> constexpr int count() { return Ptr<T>::n; }
