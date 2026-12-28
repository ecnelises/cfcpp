export module semantic_qualified_calls;
export template<class T> struct Box {
  static constexpr int get() { return sizeof(T); }
};
export template<class T> constexpr int count() { return Box<T>::get(); }
