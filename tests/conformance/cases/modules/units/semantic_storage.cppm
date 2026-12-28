export module semantic_storage;
int history;
void *allocation;
decltype(sizeof(0)) total;
export int events() { return history; }
export struct Left {
  virtual int first() const { return 35; }
};
export struct Right {
  virtual int second() const { return 7; }
  virtual ~Right() { history = history * 10 + 3; }
};
export struct Item : Left, Right {
  ~Item() override { history = history * 10 + 2; }
  void *operator new(decltype(sizeof(0)) bytes) {
    history = 1;
    total = bytes;
    return allocation = ::operator new(bytes);
  }
  void operator delete(void *p, decltype(sizeof(0)) bytes) {
    history = history * 10 + (allocation == p && bytes == total ? 4 : 9);
    ::operator delete(p);
  }
};
