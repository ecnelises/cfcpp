export module base_addresses;
export struct Left {
  int pad;
};
export struct Base {
  int value;
};
export struct Pair : Left, Base {};
export inline constexpr Pair pairs[]{{{1}, {11}}, {{2}, {31}}};
export inline constexpr const Base *sub = &pairs[1];
export inline constexpr const Base &ref = pairs[0];
export inline constexpr const Base *past = sub + 1;
#if __cplusplus >= 202603L
export inline constexpr const void *raw = sub;
#endif
