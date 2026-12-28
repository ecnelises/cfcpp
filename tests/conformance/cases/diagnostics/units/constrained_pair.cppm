export module constrained_pair;
export template<class T, int N> struct Block {
  T data[N];
};
export template<class T> struct Pair {
  T first;
  T second;
};
export template<class T> concept Eight = sizeof(T) == 8;
export template<class T, int N> concept Fits = Eight<Pair<Block<T, N + 1>>>;
export template<class T> requires Fits<T, 1>
constexpr int measure(T) { return 42; }
