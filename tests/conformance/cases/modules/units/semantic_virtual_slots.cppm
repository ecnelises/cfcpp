export module semantic_virtual_slots;

export struct Start {
  int scale(short) const;
  virtual int tag() const = 0;
  virtual int scale(int) const = 0;
  virtual int scale(char) const = 0;
};
export struct Counter { virtual int value(int) const = 0; };
export struct Item : Start, Counter {
  int n;
  explicit Item(int x);
  int value(int) const override;
  int tag() const override;
  int scale(int) const override;
  int scale(char) const override;
  virtual int add(int) const;
};

Item::Item(int x) : n(x) {}
int Item::value(int x) const { return n + x; }
int Item::tag() const { return n; }
int Item::scale(int x) const { return n * x; }
int Item::scale(char x) const { return n - x; }
int Item::add(int x) const { return n + x + 5; }
export int check(const Start &, const Counter &);
int check(const Start &a, const Counter &b) {
  return a.scale(2) + b.value(1);
}
