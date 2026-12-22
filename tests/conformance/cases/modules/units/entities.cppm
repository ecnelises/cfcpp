export module entities;
namespace api {
export struct Item {
  int n;
  friend int twice(Item v) { return v.n * 2; }
};
int internal(Item v) { return v.n; }
template <class T> int hidden(T v) { return v.n; }
export int value(Item v) { return internal(v); }
export int delta = 21;
} // namespace api
