/* cf-test
purpose = "Restore each completed arm's dispatch on rollback after a sibling throws during construction."
clauses = ["class.mi", "class.cdtor", "except.ctor"]
mode = "run"
result = 42
*/
int trace;
struct Root;
int read(Root *p);
struct Root {
  Root() { trace = read(this); }
  virtual int stage() { return 1; }
  virtual ~Root() { trace = trace * 10 + read(this); }
};
int read(Root *p) { return p->stage(); }
struct Arm : virtual Root {
  Arm() { trace = trace * 10 + read(this); }
  int stage() override { return 2; }
  ~Arm() override { trace = trace * 10 + read(this); }
};
struct Side : virtual Root {
  Side() { trace = trace * 10 + read(this); }
  int stage() override { return 3; }
  ~Side() override { trace = trace * 10 + read(this); }
};
struct Trigger : virtual Root {
  Trigger() {
    trace = trace * 10 + read(this);
    throw 13;
  }
  int stage() override { return 4; }
  ~Trigger() override { trace = -1; }
};
struct Outer : Arm, Side, Trigger {
  int stage() override { return 5; }
};
int main() {
  try {
    Outer o;
  } catch (int n) {
    return trace == 1234321 && n == 13 ? 42 : 1;
  }
  return 2;
}
