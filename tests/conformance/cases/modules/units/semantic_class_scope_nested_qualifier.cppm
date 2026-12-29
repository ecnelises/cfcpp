export module semantic_class_scope_nested_qualifier;
export template<class T> struct X {
  struct Y {
    using P = T;
    int f() const { return sizeof(typename Y::P) + 38; }
  };
};
