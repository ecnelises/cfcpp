// Keep construction and destruction in the same image. Exercise both
// compilers' virtual base adjustments on storage supplied by the other.
#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

struct Root {
  int shared;
};
struct Marker {
  long long stamp;
};
struct Prefix {
  int before;
};
struct Left : Prefix, virtual Root {
  int left;
};
struct Right : virtual Root {
  short right;
};
// Root must keep Left's inherited slot even though Marker is initialized first.
struct Diamond : virtual Marker, Left, Right {
  int payload;
};
// The Root subobject is at a negative displacement from each arm's vbptr.
struct Outer : virtual Left, virtual Right {
  int last;
};
struct Reader : virtual Root {
  int plus;
  virtual int add(int x) const { return shared + plus + x; }
};
#pragma pack(push, 1)
struct Packed : Prefix, virtual Root {
  char tag;
};
#pragma pack(pop)

using Check = int (*)(Diamond *, Left *, Right *, Root *, Marker *, Outer *,
                      Left *, Right *, Root *, Packed *, Reader *, int, int,
                      int, int);
extern "C" API int exchange(Check);

#ifdef PROVIDER
extern "C" API int exchange(Check check) {
  Diamond d[2];
  Outer o[2];
  Packed p[2];
  Reader r[2];
  d[0].before = 19;
  d[0].left = 11;
  d[0].right = 12;
  d[0].payload = 4;
  d[0].shared = 15;
  d[0].stamp = 0x123456789abcdefLL;
  o[0].before = 3;
  o[0].left = 5;
  o[0].right = 7;
  o[0].last = 9;
  o[0].shared = 18;
  p[0].before = 8;
  p[0].tag = 9;
  p[0].shared = 25;
  r[0].shared = 30;
  r[0].plus = 10;
  int result = check(d, d, d, d, d, o, o, o, o, p, r, sizeof(Diamond),
                     sizeof(Outer), sizeof(Packed), sizeof(Reader));
  if (result != 42)
    return result;
  if (d[0].shared != 21 || d[1].shared != 35 || d[1].stamp != 47 ||
      d[1].payload != 37 || d[1].right != 7)
    return 9;
  if (o[0].shared != 30 || o[1].shared != 36 || o[1].left != 8 ||
      o[1].last != 6)
    return 10;
  return p[1].tag == 3 && p[1].shared == 39 && r[1].add(1) == 42 ? 42 : 11;
}
#else
Root *from_left(Left *p) { return p; }
Root *from_right(Right *p) { return p; }
int inspect(Diamond *d, Left *l, Right *r, Root *base, Marker *m, Outer *o,
            Left *ol, Right *orr, Root *ob, Packed *p, Reader *reader, int ds,
            int os, int ps, int rs) {
  if (ds != sizeof(Diamond) || os != sizeof(Outer) || ps != sizeof(Packed) ||
      rs != sizeof(Reader))
    return 1;
  if (l != static_cast<Left *>(d) || r != static_cast<Right *>(d) ||
      base != static_cast<Root *>(d) || m != static_cast<Marker *>(d) ||
      from_left(l) != base || from_right(r) != base)
    return 2;
  if (ol != static_cast<Left *>(o) || orr != static_cast<Right *>(o) ||
      ob != static_cast<Root *>(o) || from_left(ol) != ob ||
      from_right(orr) != ob)
    return 3;
  if (from_left(nullptr) || from_right(nullptr))
    return 4;
  if (d->stamp != 0x123456789abcdefLL || d->payload != 4 || d->before != 19 ||
      l->left != 11 || r->right != 12 || l->shared != 15)
    return 5;
  if (o->before + ol->left + orr->right + o->last + orr->shared != 42)
    return 6;
  if (p->before + p->tag + p->shared != 42 || reader->add(2) != 42)
    return 7;
  r->shared = l->shared + 6;
  ol->shared = orr->shared + 12;
  if (d->shared != 21 || o->shared != 30)
    return 8;
  d[1].payload = 37;
  d[1].right = 7;
  d[1].stamp = 47;
  from_right(&d[1])->shared = 35;
  o[1].last = 6;
  o[1].left = 8;
  from_left(&o[1])->shared = 36;
  p[1].tag = 3;
  p[1].shared = 39;
  reader[1].plus = 20;
  reader[1].shared = 21;
  return 42;
}
int main() { return exchange(inspect); }
#endif
