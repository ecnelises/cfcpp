export module counters;
constexpr int bias = 2;
int private_count = 1;
export namespace meter {
  struct Pair { int low; int high; };
  extern int ticks;
  extern int queue[];
  alignas(16) extern int delta;
  constexpr long long minimum = -3;
  inline constexpr unsigned long long mask = 0xffffffffffffffffULL;
  const int limit = 40 + bias;
  constexpr double scale = 0.5;
  constexpr bool ready = true;
  constexpr const int *none = nullptr;
  constinit int count = 31;
  Pair pair{1, 2};
  thread_local int lane = 1;
  int adjust();
  int *same();
  const unsigned long long *shared() { return &mask; }
}
namespace meter {
  int ticks = 1;
  int queue[2] = {1, 2};
}
