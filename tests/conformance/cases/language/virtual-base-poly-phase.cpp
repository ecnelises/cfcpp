/* cf-test
purpose = "Dispatch through the common root during construction and destruction of distinct arms sharing it."
clauses = ["class.mi", "class.cdtor", "class.virtual"]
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
struct Final : Arm, Side {
  Final() { trace = trace * 10 + read(this); }
  int stage() override { return 4; }
  ~Final() override { trace = trace * 10 + read(this); }
};
int main() {
  {
    Final f;
    if (trace != 1234 || read(&f) != 4)
      return 1;
  }
  return trace == 12344321 ? 42 : 2;
}
