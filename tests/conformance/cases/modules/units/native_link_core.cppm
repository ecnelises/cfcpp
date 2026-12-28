export module interop.core;
export namespace wire {
struct Item {
  int quantity;
  int value(int) const;
};
int Item::value(int scale) const { return quantity * scale; }
int result = 2;
int use(const Item *p, int scale) { return p->value(scale) + result; }
} // namespace wire
