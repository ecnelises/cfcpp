export module expose_noninline_fn;
namespace {
struct Hidden {
  int value;
};
int secret = 30;
} // namespace
static int helper(int x) { return x + 2; }
static constexpr int k = 10;
export int from_noninline() {
  Hidden h{secret};
  return helper(h.value);
}
export inline int from_inline() {
  struct Local {
    int v;
  };
  Local loc{k};
  return loc.v;
}
