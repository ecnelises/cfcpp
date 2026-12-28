export module negative_reflection_signature_member_template;
export template<class T> struct X {
  template<class U> constexpr int f(U, int n) const { return n; }
};
