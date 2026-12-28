export module semantic_qualified_fn;
export template<class T> struct M {
  T x;
  constexpr int read() const { return x; }
};
export template<class T> constexpr auto get() { return &M<T>::read; }
