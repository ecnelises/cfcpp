export module semantic_part_using_macros:core;

#define FNS                                                                    \
  int f(int x) { return x + 2; }                                               \
  int f(int x, int y) { return x + y; }
export namespace N {
FNS
}
