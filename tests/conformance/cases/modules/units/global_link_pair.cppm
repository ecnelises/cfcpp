export module global_link_pair;
extern "C++" {
namespace wire {
struct Pair {
  int a, b;
};
int sum(Pair p) { return p.a + p.b; }
} // namespace wire
}
