export module bound_bridge;
export import generated;
export template<class T, int N, int Extra = N + 1>
  requires (N > 0)
constexpr int read(T row) { return total(row) + Extra; }
export inline constexpr auto reader = ^^read;
export template<class T, int N, int Extra = N + 1>
constexpr int read(T*) { return 0; }
