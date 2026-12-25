export module concrete;
export namespace api {
template <class T, int N = 2> struct Box {
  T data[N];
};
template <class T> struct Ptr {
  T *target;
};
struct Node {
  int value;
  Ptr<Node> next;
};
struct Holder {
  Box<int, 2> pair;
};
using IntPair = Box<int, 2>;
constexpr Box<int, 2> origin{{10, 32}};
constexpr const int *origin_second = &origin.data[1];
int sum(Box<int, 2> b) { return b.data[0] + b.data[1]; }
int read_ptr(const Box<int, 2> *b) { return b->data[0] + b->data[1]; }
int read_ref(const IntPair &b) { return b.data[0] + b.data[1]; }
Box<int, 2> make_pair(int a, int b) { return {{a, b}}; }
int walk(const Node &n) { return n.next.target ? n.value + n.next.target->value : n.value; }
} // namespace api
