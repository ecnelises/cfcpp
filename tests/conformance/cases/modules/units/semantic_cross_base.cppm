export module semantic_cross_base;

export template <class T>
concept Wide = sizeof(T) >= 4;

export constexpr int kBias = 2;

export constexpr int twice(int x) { return x * 2; }

export template <class T> constexpr T add_bias(T x) { return x + kBias; }
