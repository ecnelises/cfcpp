export module semantic_class_scope_reference_field;
export template<class T> struct X {
  using S = X;
  S &ref;
};
