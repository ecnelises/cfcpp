export module semantic_array_storage;
int calls;
void *allocation;
decltype(sizeof(0)) total;
export int history() { return calls; }
export struct Item {
  int n;
  ~Item() { calls += n; }
  static void *operator new[](decltype(sizeof(0)) size) {
    total = size;
    return allocation = ::operator new[](size);
  }
  static void operator delete[](void *p, decltype(sizeof(0)) size) noexcept {
    if (size == total && p == allocation)
      calls += 30;
    ::operator delete[](p);
  }
};
