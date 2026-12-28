export module semantic_qualified_chain;
export template<class T> struct Box {
  static constexpr int n = sizeof(T);
};
export template<class T> struct Inner {
  static constexpr int n = Box<T>::n + 2;
};
