export module mixed_bridge;
export import generated;
export template<class T, int N> struct Block {
  T row;
  static constexpr int width = N;
};
export template<class T, int N, int Extra = N + 1>
  requires (N > 0)
using Packet = Block<T, Extra>;
export template<class T, int N> inline constexpr int width = Packet<T, N>::width;
