export module negative_reflection_signature_static;
export template<class T> struct X {
  static constexpr int f(const T &, int n) { return n; }
};
