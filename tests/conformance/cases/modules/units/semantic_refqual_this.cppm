export module semantic_refqual_this;

export template <class T> struct QualBox {
  T v = 0;
  constexpr T pick() & { return v + 1; }
  constexpr T pick() const & { return v + 2; }
  constexpr T pick() && { return v + 3; }
  constexpr T pick() const && { return v + 4; }
  constexpr explicit operator T() const & { return v + 5; }
  constexpr explicit operator T() && { return v + 6; }
#if __cplusplus >= 202302L
  constexpr T get_explicit(this const QualBox &self, T add) {
    return self.v + add;
  }
  constexpr T &mut_explicit(this QualBox &self) { return self.v; }
#endif
};
