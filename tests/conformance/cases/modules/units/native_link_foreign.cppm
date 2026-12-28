export module interop.type;
export namespace wire {
struct First {
  int n;
};
struct Second {
  int n;
};
enum class Mode { check = 1 };
} // namespace wire
export extern "C++" int total(wire::First a, wire::Second b, wire::Mode m,
                              const wire::First &c) {
  return a.n + b.n + int(m) + c.n;
}
