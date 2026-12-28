export module negative_reflection_signature_member;
export template<class T> struct X {
  constexpr int f(T, int n) const { return n; }
};
