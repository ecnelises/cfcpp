export module semantic_reflection_signature_default_assign;
export template<class T> struct X {
  T v;
  constexpr X(T x) : v(x) {}
  X &operator=(const X &) = default;
};
