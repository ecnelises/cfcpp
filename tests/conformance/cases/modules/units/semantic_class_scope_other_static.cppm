export module semantic_class_scope_other_static;
export template<class T> struct X {
  static constexpr int V = sizeof(T);
  int f() const { return ::X<int>::V + 38; }
};
