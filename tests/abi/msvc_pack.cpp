// Both translation units see the same layout, including a record
// returned in RAX and one returned through hidden result storage.
#include <stddef.h>

namespace wire {
struct alignas(16) Header {
  char type;
};
struct Body {
  int id;
  long long data;
};
#define WIRE(N) __pragma(pack(push, wire, N))
WIRE(1)
struct Prefix : Header {
  int length;
};
struct Item {
  char tag;
  int value;
};
struct Pair {
  char code;
  int start;
  short length;
  char kind;
};
struct Frame {
  char tag;
  Body body;
  Item tail[2];
  unsigned a : 5;
  unsigned b : 17;
};

#pragma pack(push, 2)
template <class T> struct Message {
  char tag;
  T data;
  char end;
};
#pragma pack(pop, wire)
struct Trailer {
  char tag;
  int value;
};

static_assert(sizeof(Prefix) == 16 && alignof(Prefix) == 16);
static_assert(offsetof(Prefix, length) == 1);
static_assert(sizeof(Item) == 5 && alignof(Item) == 1);
static_assert(sizeof(Pair) == 8 && offsetof(Pair, length) == 5);
static_assert(sizeof(Frame) == 31 && offsetof(Frame, tail) == 17);
static_assert(sizeof(Message<long long>) == 12);
static_assert(alignof(Message<long long>) == 2);
static_assert(sizeof(Trailer) == 8 && alignof(Trailer) == 4);

struct Barrier {
  char tag;
  unsigned char a : 3;
  unsigned long long : 0;
  unsigned b : 5;
  unsigned : 0;
  char end;
};
struct NoBarrier {
  char tag;
  unsigned : 0;
  char end;
};
union Flags {
  unsigned bits : 7;
  char tag;
};
struct Dynamic {
  int n;
#pragma pack(push, 1)
  char tag;
};
#pragma pack(pop)
static_assert(sizeof(Barrier) == 16 && alignof(Barrier) == 8);
static_assert(offsetof(Barrier, end) == 12);
static_assert(sizeof(NoBarrier) == 2 && offsetof(NoBarrier, end) == 1);
static_assert(sizeof(Flags) == 4 && alignof(Flags) == 1);
static_assert(sizeof(Dynamic[2]) == 10 && alignof(Dynamic) == 4);

int sum(const Barrier &, const Flags &, const Dynamic *);
Pair rotate(Pair);
Frame transform(Frame, Item, int Item::*);
void update(Prefix &, Message<long long> &);

#ifdef PROVIDER
int sum(const Barrier &b, const Flags &flags, const Dynamic *objects) {
  return b.tag + b.a + b.b + b.end + int(flags.bits) + objects[1].n;
}
Pair rotate(Pair p) {
  return {p.kind, p.start + p.length, p.length, p.code};
}
Frame transform(Frame frame, Item item, int Item::*field) {
  frame.body.data += item.*field + frame.body.id;
  frame.tail[1] = item;
  frame.b += frame.a;
  return frame;
}
void update(Prefix &prefix, Message<long long> &msg) {
  prefix.length += prefix.type;
  msg.data += prefix.length;
}
#endif
} // namespace wire

#ifndef PROVIDER
int main() {
  using namespace wire;
  auto pair = rotate({2, 35, 7, 5});
  if (pair.code != 5 || pair.start != 42 || pair.length != 7 || pair.kind != 2)
    return 1;
  Frame frame{3, {2, 20}, {{1, 10}, {2, 7}}, 4, 38};
  auto copy = transform(frame, {6, 20}, &Item::value);
  if (copy.body.data != 42 || copy.b != 42 || copy.tail[1].tag != 6 ||
      copy.tail[0].value != 10 || copy.tail[1].value != 20)
    return 2;
  if (frame.body.data != 20 || frame.b != 38 || frame.tail[1].value != 7)
    return 3;
  Prefix prefix{{3}, 9};
  Message<long long> message{1, 30, 2};
  update(prefix, message);
  if (prefix.length != 12 || message.tag != 1 || message.end != 2)
    return 4;
  Barrier barrier{1, 5, 12, 2};
  Flags flags{7};
  Dynamic objects[2]{{0, 1}, {15, 2}};
  if (sum(barrier, flags, objects) != 42)
    return 5;
  return int(message.data);
}
#endif
