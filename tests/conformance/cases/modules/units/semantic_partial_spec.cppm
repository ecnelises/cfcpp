export module semantic_partial_spec;

export template <class T>
struct Traits {
  static constexpr int rank = 0;
};

template <class T>
struct Traits<T *> {
  static constexpr int rank = 1;
  using elem = T;
};

template <class T>
struct Traits<const T *> {
  static constexpr int rank = 2;
  using elem = T;
};

template <class T, int N>
struct Traits<T[N]> {
  static constexpr int rank = 3;
  static constexpr int size = N;
};

export template <class T, class U>
struct Pair {
  T a;
  U b;
  static constexpr bool same = false;
};

template <class T>
struct Pair<T, T> {
  T a;
  T b;
  static constexpr bool same = true;
  constexpr T sum() const { return a + b; }
};

export template <class T>
struct Box {
  static constexpr int kind = 0;
};

template <class T>
  requires (sizeof(T) >= 4)
struct Box<T> {
  static constexpr int kind = 4;
};
