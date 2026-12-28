// Build the two sides independently. In particular, a DLL must not
// rely on the linker selecting one common inline constructor body.
#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

struct Empty {};
struct Other {};
struct Plain {
  int number;
};
struct Byte {
  char byte;
};
struct First {
  int left;
  virtual int sum() const = 0;
};
struct Second {
  virtual int diff() const = 0;
};
struct Mixed : Plain, First, Empty, Byte, Second {
  char tag;
  int right;
  int sum() const override { return left + right; }
  int diff() const override { return number - byte; }
  virtual int total() const { return sum() + diff() + tag; }
};
struct EmptyHead : Empty {
  char head;
};
struct Aligned : EmptyHead, Other {
  alignas(16) int value;
  virtual int get() const { return value + head; }
};
struct Tail : First, Empty, Other {
  unsigned char low : 3;
  unsigned char high : 5;
  int sum() const override { return left + low + high; }
};
struct alignas(32) End : Second, Empty {
  int diff() const override { return 42; }
};

using Check = int (*)(Mixed *, First *, Second *, Plain *, Empty *, Byte *,
                      Aligned *, Other *, Tail *, Other *, End *, Empty *, int,
                      int, int);
extern "C" API int exchange(Check);

#ifdef PROVIDER
extern "C" API int exchange(Check check) {
  Mixed m[2];
  Aligned a[2];
  Tail t[2];
  End end;
  m[0].number = 13;
  m[0].left = 7;
  m[0].right = 17;
  m[0].byte = 2;
  m[0].tag = 7;
  a[0].head = 12;
  a[0].value = 30;
  t[0].left = 20;
  t[0].low = 3;
  t[0].high = 19;
  int result = check(m, m, m, m, m, m, a, a, t, t, &end, &end, sizeof(Mixed),
                     sizeof(Aligned), sizeof(Tail));
  if (result != 42)
    return result;
  return m[1].left == 15 && m[1].right == 27 && a[1].value == 51 &&
                 t[1].low == 5 && t[1].high == 27
             ? 42
             : 9;
}
#else
int inspect(Mixed *m, First *first, Second *second, Plain *plain, Empty *empty,
            Byte *byte, Aligned *a, Other *other, Tail *t, Other *last,
            End *end, Empty *at, int ms, int as, int ts) {
  if (at != static_cast<Empty *>(end) || end->diff() != 42)
    return 8;
  if (ms != sizeof(Mixed) || as != sizeof(Aligned) || ts != sizeof(Tail))
    return 1;
  if (first != static_cast<First *>(m) || second != static_cast<Second *>(m) ||
      plain != static_cast<Plain *>(m) || empty != static_cast<Empty *>(m) ||
      byte != static_cast<Byte *>(m))
    return 2;
  if (other != static_cast<Other *>(a) || last != static_cast<Other *>(t))
    return 3;
  if (first->sum() != 24 || second->diff() != 11 || m->total() != 42)
    return 4;
  if (m->left != 7 || m->right != 17 || m->number != 13 || m->tag != 7 ||
      m->byte != 2)
    return 5;
  if (a->head != 12 || a->value != 30 || a->get() != 42)
    return 6;
  if (t->low != 3 || t->high != 19 || t->sum() != 42)
    return 7;
  m[1].left = 15;
  m[1].right = 27;
  a[1].value = 51;
  t[1].low = 5;
  t[1].high = 27;
  return 42;
}
int main() { return exchange(inspect); }
#endif
