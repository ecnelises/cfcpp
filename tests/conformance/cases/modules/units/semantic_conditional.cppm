export module semantic_conditional;

export constexpr int abs_val(int x) { return x < 0 ? -x : x; }
export constexpr int clamp(int x, int lo, int hi) {
  return x < lo ? lo : (x > hi ? hi : x);
}

export struct Range {
  int lo;
  int hi;
  constexpr int span() const { return hi > lo ? hi - lo : 0; }
};

export template <int N> struct ClampedBuf {
  int data[N > 0 ? N : 1];
};

export template <class T> constexpr int weight_v = sizeof(T) >= 4 ? 42 : 7;
