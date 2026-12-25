struct Item {
  int value;
  Item(int, int = 1);
};
struct Row { Item item = 20; };
Item::Item(int n, int k) : value(n + k) {}
int peer() { Row r; return r.item.value; }
