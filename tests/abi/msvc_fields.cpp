// Microsoft x64 uses signed byte offsets for these data members.
// The first field has offset zero. A null pointer is all ones.
namespace fields {
struct Left {
  int first, spare;
};
struct Right {
  int second;
};
struct Both : Left, Right {
  int last;
};
using L = int Left::*;
using R = int Right::*;
using D = int Both::*;
using View = const int Left::*;
struct Table {
  char index;
  L key;
  D values[3];
  char tag;
};
struct Wrapper {
  D ptr;
};
static_assert(sizeof(L) == 4 && sizeof(D) == 4);
static_assert(sizeof(Table) == 24 && alignof(Table) == 4);

extern L first;
extern D second;
extern D empty;
extern View view;
extern Table table;

D adjust(R);
R restore(D);
D select(D, D);
bool equal(const D &, const D &);
int add(Both &, L, D, R, D);
Wrapper wrap(D);
struct Picker {
  int index;
  D get(const Table &) const;
};
template <class T> T echo(T p) { return p; }

#ifdef PROVIDER
template L echo<L>(L);
template D echo<D>(D);
L first = &Left::first;
D second = &Right::second;
D empty;
View view = &Left::spare;
Table table{1, &Left::first, {&Both::last, &Right::second}, 2};

D adjust(R p) { return p; }
R restore(D p) { return static_cast<R>(p); }
D select(D a, D b) { return a ? a : b; }
bool equal(const D &a, const D &b) { return a == b; }
int add(Both &obj, L a, D b, R c, D d) {
  return obj.*a + obj.*b + obj.*c + obj.*d;
}
Wrapper wrap(D p) { return {p}; }
D Picker::get(const Table &t) const { return t.values[index]; }
#else
extern template L echo<L>(L);
extern template D echo<D>(D);
#endif
} // namespace fields

#ifndef PROVIDER
int main() {
  using namespace fields;
  Both obj{{4, 2}, {12}, 14};
  if (empty || !first || first != &Left::first || obj.*view != 2)
    return 1;
  if (adjust(nullptr) || restore(nullptr) || adjust(&Right::second) != second)
    return 2;
  if (restore(second) != &Right::second || obj.*second != 12)
    return 3;
  if (table.index != 1 || table.key != first || table.tag != 2 ||
      table.values[2] || !equal(second, table.values[1]))
    return 4;
  Picker pick{1};
  if (pick.get(table) != second || wrap(&Both::last).ptr != table.values[0])
    return 5;
  if (select(nullptr, first) != &Left::first || select(first, second) != first)
    return 6;
  if (echo(first) != first || echo(second) != second || echo(empty))
    return 7;
  D pointers[3] = {first, second, nullptr};
  const unsigned char *raw = reinterpret_cast<const unsigned char *>(pointers);
  for (int i = 0; i != 4; ++i)
    if (raw[i] || raw[i + 4] != (i ? 0 : 8) || raw[i + 8] != 255)
      return 8;
  return add(obj, table.key, second, &Right::second, table.values[0]);
}
#endif
