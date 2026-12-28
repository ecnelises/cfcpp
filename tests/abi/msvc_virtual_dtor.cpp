// Only a complete object owns the shared base. Record destructor bodies,
// ordinary members and virtual bases in the order the client observes.
#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

namespace tree {
struct Trace {
  int digits = 0;
  void append(int n) { digits = digits * 10 + n; }
};
struct Leaf {
  Trace *out;
  int digit;
  ~Leaf() { out->append(digit); }
};
struct API Root {
  Trace *log;
  int code;
  Root(Trace *, int);
  ~Root();
};
struct API Arm : virtual Root {
  Leaf member;
  Arm(Trace *);
  ~Arm();
};
// Only these two methods cross the DLL boundary.
struct Branch : virtual Root {
  Leaf member;
  API Branch(Trace *);
  API ~Branch();
};
struct API Node : virtual Root {
  Node(Trace *);
  virtual ~Node();
};
#ifdef PROVIDER
Root::Root(Trace *out, int digit) : log(out), code(digit) {}
Root::~Root() { log->append(code); }
Arm::Arm(Trace *out) : Root(out, 1), member{out, 2} {}
Arm::~Arm() { log->append(3); }
Branch::Branch(Trace *out) : Root(out, 4), member{out, 5} {}
Branch::~Branch() { log->append(6); }
Node::Node(Trace *out) : Root(out, 7) {}
Node::~Node() { log->append(8); }
#else
struct Joined : Arm, Branch {
  int extra[5]{};
  Leaf tail;
  Joined(Trace *out) : Root(out, 9), Arm(out), Branch(out), tail{out, 7} {}
  ~Joined() { log->append(8); }
};
struct Next : Node {
  int extra[7]{};
  Next(Trace *out) : Root(out, 3), Node(out) {}
  ~Next() override { log->append(1); }
};
#endif
} // namespace tree
#ifndef PROVIDER
int main() {
  tree::Trace t;
  {
    tree::Arm a(&t);
  }
  if (t.digits != 321)
    return 1;
  t.digits = 0;
  {
    tree::Branch b(&t);
  }
  if (t.digits != 654)
    return 2;
  t.digits = 0;
  {
    tree::Joined j(&t);
    if (static_cast<tree::Root *>(static_cast<tree::Arm *>(&j)) !=
        static_cast<tree::Root *>(static_cast<tree::Branch *>(&j)))
      return 3;
  }
  if (t.digits != 8765329)
    return 4;
  t.digits = 0;
  {
    tree::Node node(&t);
    tree::Next next(&t);
  }
  if (t.digits != 18387)
    return 5;
  return 42;
}
#endif
