export module semantic_qualified_globalns;
export namespace lib {
template<class T> struct A {
  static constexpr int n = sizeof(T);
};
} // namespace lib
export namespace nested {
template<class T> constexpr int get() { return ::lib::A<T>::n; }
} // namespace nested
