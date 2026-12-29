export module semantic_class_scope_nested_pointer;
export template<class T> struct X {
  struct Y {
    using Z = Y;
    Z *p;
    int f() const { return p ? 1 : 42; }
  };
};
