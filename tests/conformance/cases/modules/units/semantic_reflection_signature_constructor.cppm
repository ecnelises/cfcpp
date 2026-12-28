export module semantic_reflection_signature_constructor;
export template<class T> struct X {
  int n;
  constexpr X(T, int k) : n(k) {}
};
