// A client compiled by either compiler must observe exactly one
// destruction of each base and member, in reverse construction order.
#ifdef SHARED
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

struct API Leaf {
  int *trace;
  int digit;
  Leaf(int *p, int n);
  ~Leaf();
};
struct API Branch : Leaf {
  Leaf part;
  explicit Branch(int *p);
  ~Branch();
};
struct API Tree {
  Branch branch;
  Leaf tail;
  explicit Tree(int *p);
  ~Tree();
};

struct API Tracker {
  static int active;
  int value;
  Tracker();
  Tracker(const Tracker &);
  Tracker &operator=(const Tracker &);
  ~Tracker();
};
struct API Wrap {
  Tracker elem;
};
struct API Defaulted {
  Tracker elem;
  Defaulted() = default;
  ~Defaulted() = default;
};

#ifdef PROVIDER
Leaf::Leaf(int *p, int n) : trace(p), digit(n) {}
Leaf::~Leaf() { *trace = *trace * 10 + digit; }
Branch::Branch(int *p) : Leaf(p, 1), part(p, 2) {}
Branch::~Branch() {
  *trace = *trace * 10 + 4;
  if (digit == 1)
    return;
  *trace = *trace * 10 + 6;
}
Tree::Tree(int *p) : branch(p), tail(p, 3) {}
Tree::~Tree() { *tail.trace = *tail.trace * 10 + 5; }
int Tracker::active = 0;
Tracker::Tracker() : value(7) { ++active; }
Tracker::Tracker(const Tracker &r) : value(r.value + 1) { ++active; }
Tracker &Tracker::operator=(const Tracker &r) {
  value = r.value + 2;
  return *this;
}
Tracker::~Tracker() { --active; }
#else
int main() {
  int trace = 0;
  {
    Branch b(&trace);
  }
  if (trace != 421)
    return 1;
  trace = 0;
  {
    Branch b(&trace);
    b.digit = 7;
  }
  if (trace != 4627)
    return 7;
  trace = 0;
  {
    Tree t(&trace);
  }
  if (trace != 53421)
    return 2;
  {
    Defaulted d;
    Wrap a;
    Wrap b(a);
    Wrap c(static_cast<Wrap &&>(b));
    if (d.elem.value != 7 || a.elem.value != 7 || b.elem.value != 8 ||
        c.elem.value != 9 || Tracker::active != 4)
      return 3;
    a = c;
    if (a.elem.value != 11)
      return 4;
    b = static_cast<Wrap &&>(a);
    if (b.elem.value != 13)
      return 5;
  }
  if (Tracker::active)
    return 6;
  return 42;
}
#endif
