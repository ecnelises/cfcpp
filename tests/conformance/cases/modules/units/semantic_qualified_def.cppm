export module semantic_qualified_def;
export template<class T> struct Box {
  static constexpr int n = sizeof(T);
};
export template<class T, int N = Box<T>::n> constexpr int count() { return N; }
