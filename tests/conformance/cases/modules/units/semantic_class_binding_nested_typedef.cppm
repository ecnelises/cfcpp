export module semantic_class_binding_nested_typedef;
export template<class T> struct X {
  struct Y {
    static constexpr int n = sizeof(T);
    using B = T[n];
    B a;
  };
};
