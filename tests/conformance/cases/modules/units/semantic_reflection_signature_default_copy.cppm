export module semantic_reflection_signature_default_copy;
export template<class T> struct X {
  T v;
  constexpr X(T x) : v(x) {}
  X(const X &) = default;
};
