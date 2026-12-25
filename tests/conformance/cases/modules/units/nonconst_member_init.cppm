export module nonconst_member_init;
export int base_offset = 10;
export int seed() { return 20; }
export int bump(int v) { return v + 2; }
export struct RuntimeCfg {
  int a = seed();
  int b = bump(a) + base_offset;
};
export template <int K> struct TmplCfg {
  int v = bump(base_offset) + K;
};
