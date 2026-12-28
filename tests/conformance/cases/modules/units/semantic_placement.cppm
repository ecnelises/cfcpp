export module semantic_placement;
int calls;
export int state() { return calls; }
export struct Item {
  static void *operator new(decltype(sizeof(0)) n, int tag) {
    calls = tag;
    return ::operator new(n);
  }
  static void operator delete(void *p, int tag) {
    calls += tag;
    ::operator delete(p);
  }
  Item() { throw 1; }
};
