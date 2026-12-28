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

struct Note {};
struct Stamp {};
struct Count {
  int n;
};
struct Empty : Note {};
struct Tail : virtual Empty {
  int value;
};
struct Arm : virtual Note, virtual Count {
  int score;
};
struct Reversed : virtual Count, Arm {
  int bonus;
};
struct Side : virtual Empty {
  int extra;
};
struct Joined : virtual Stamp, Tail, Side {
  int value;
};
struct Outer : virtual Arm {
  int x;
};
#pragma pack(push, 1)
struct Tight : virtual Note, virtual Stamp {
  char tag;
};
#pragma pack(pop)

struct Observed {
  Tail *tail;
  Empty *end;
  Arm *arm;
  Note *note;
  Count *count;
  Reversed *rev;
  Arm *part;
  Note *mark;
  Count *number;
  Joined *both;
  Tail *left;
  Side *right;
  Stamp *stamp;
  Empty *via_left;
  Note *via_right;
  Outer *outer;
  Arm *link;
  Note *nested;
  Count *data;
  Tight *packet;
  Note *first;
  Stamp *second;
  unsigned sizes[6];
};

using Check = int (*)(Observed *);
extern "C" API int inspect_objects(Check);

#ifdef PROVIDER
extern "C" API int inspect_objects(Check check) {
  Tail t[2]{};
  Arm a[2]{};
  Reversed rev[2]{};
  Joined j[2]{};
  Outer o[2]{};
  Tight p[2]{};
  t[1].value = 42;
  a->n = 22;
  a->score = 20;
  rev->n = 17;
  rev->score = 13;
  rev->bonus = 12;
  j->value = 19;
  j->extra = 23;
  o->n = 12;
  o->x = 17;
  o->score = 13;
  p->tag = 42;
  Side *right = j;
  Observed h{t,
             t + 1,
             a,
             a,
             a,
             rev,
             rev,
             rev,
             rev,
             j,
             j,
             j,
             j,
             j,
             right,
             o,
             o,
             o,
             o,
             p,
             p,
             p,
             {sizeof(Tail), sizeof(Arm), sizeof(Reversed), sizeof(Joined),
              sizeof(Outer), sizeof(Tight)}};
  int n = check(&h);
  if (n != 42)
    return n;
  if (t[0].value != 3 || t[1].value != 42 || a[1].n != 33 || a[1].score != 9)
    return 11;
  if (rev[1].n != 21 || rev[1].score != 20 || rev[1].bonus != 1)
    return 12;
  if (j[1].extra != 41 || j[1].value != 1 || o[1].n != 29 || o[1].x != 13 ||
      p[1].tag != 7)
    return 13;
  return 42;
}
#else
Note *get_note(Arm *p) { return p; }
Count *get_count(Arm *p) { return p; }
Empty *get_empty(Tail *p) { return p; }
Note *get_side(Side *p) { return p; }
int view(Observed *raw) {
  auto &h = *raw;
  unsigned sizes[] = {sizeof(Tail),   sizeof(Arm),   sizeof(Reversed),
                      sizeof(Joined), sizeof(Outer), sizeof(Tight)};
  for (int i = 0; i != 6; ++i)
    if (h.sizes[i] != sizes[i])
      return 1;
  if (get_empty(h.tail + 1) != h.end || h.tail[1].value != 42)
    return 2;
  if (get_note(h.arm) != h.note || get_count(h.arm) != h.count ||
      h.arm->n + h.arm->score != 42)
    return 3;
  if (get_note(h.part) != h.mark || get_count(h.part) != h.number ||
      h.part != static_cast<Arm *>(h.rev))
    return 4;
  if (h.rev->n + h.part->score + h.rev->bonus != 42)
    return 5;
  if (get_side(h.right) != h.via_right || get_empty(h.left) != h.via_left ||
      h.stamp != static_cast<Stamp *>(h.both))
    return 6;
  if (h.both->value + h.right->extra != 42)
    return 7;
  if (get_note(h.link) != h.nested || get_count(h.link) != h.data ||
      h.link != static_cast<Arm *>(h.outer))
    return 8;
  if (h.link->n + h.outer->x + h.link->score != 42 || h.packet->tag != 42)
    return 9;
  if (static_cast<Note *>(h.packet) != h.first ||
      static_cast<Stamp *>(h.packet) != h.second)
    return 10;
  h.tail->value = 3;
  h.arm[1].n = 33;
  h.arm[1].score = 9;
  h.rev[1].n = 21;
  h.rev[1].score = 20;
  h.rev[1].bonus = 1;
  h.both[1].extra = 41;
  h.both[1].value = 1;
  h.outer[1].n = 29;
  h.outer[1].x = 13;
  h.packet[1].tag = 7;
  return 42;
}
int main() { return inspect_objects(view); }
#endif
