export module semantic_template_ops;

export template <class T, int N>
struct FixedVec {
  T data[N];
  constexpr T operator[](int i) const { return data[i]; }
  constexpr T operator()(int i) const { return data[i]; }
  constexpr explicit operator T() const { return data[0]; }
};

export template <class T>
struct Adder {
  T bias;
  constexpr T operator()(T x) const { return x + bias; }
  constexpr T operator+(T x) const { return bias + x; }
  constexpr T operator-() const { return -bias; }
  constexpr operator bool() const { return bias != 0; }
};
