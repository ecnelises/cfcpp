export module semantic_qualified_index;
export template<class T> struct Box {
  static constexpr int n = sizeof(T);
};
export template<class... T> constexpr int count() { return Box<T...[1]>::n; }
