export module readings;
export struct Cell {
  int value;
  bool valid;
};
export struct Frame {
  Cell cells[2];
  const int *extra;
};
export constexpr Frame frame = {{{10, true}, {32, true}}, nullptr};
export inline constexpr int offsets[2][2] = {{5, 3}, {7, 8}};
export constexpr char label[] = "test";
export const int *origin() { return &offsets[1][1]; }
export struct Entry {
  unsigned value : 7;
  mutable int cache;
};
export constexpr Entry reading{42, 0};
