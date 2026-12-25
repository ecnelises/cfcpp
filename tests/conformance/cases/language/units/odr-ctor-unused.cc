struct Item { Item(int, int); Item(int, int, int); };
template<class T> class D { T x = 0; };
Item::Item(int, int = 0) {}
int peer() { D<Item> d; return 21; }
