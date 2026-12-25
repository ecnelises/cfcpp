export module semantic_deleted;

export int accept(int x) { return x; }
export int accept(double) = delete;

#if __cplusplus >= 202603L
export void forbidden() = delete("do not call");
#endif

export struct MoveOnly {
  int v;
  constexpr MoveOnly(int x) : v(x) {}
  MoveOnly(const MoveOnly &) = delete;
  MoveOnly &operator=(const MoveOnly &) = delete;
  MoveOnly(MoveOnly &&) = default;
};
