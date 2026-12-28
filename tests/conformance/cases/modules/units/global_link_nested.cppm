export module global_link_nested;
extern "C++" {
namespace wire {
struct Outer {
  struct Pair {
    int x;
  };
};
int value(Outer::Pair p) { return p.x; }
} // namespace wire
}
