export module semantic_class_scope_namespace_static;
export namespace N {
template<class T> struct X {
  static constexpr int V = 42;
  int f() const { return N::X<T>::V; }
};
} // namespace N
