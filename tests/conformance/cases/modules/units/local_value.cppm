export module local_value;
static constexpr int increment = 2;
static constexpr int twice(int n) { return n * 2; }
export constexpr int base = twice(20);
export inline int compute(int n) { return n + increment; }
