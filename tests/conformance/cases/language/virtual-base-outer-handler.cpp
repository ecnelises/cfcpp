/* cf-test
purpose = "Pointer and object handlers adjust from an intermediate base to the shared root."
clauses = ["class.mi", "except.throw", "except.handle"]
mode = "run"
result = 42
*/
struct Root {
  int value;
};
struct Prefix {
  int prefix;
};
struct Arm : Prefix, virtual Root {
  int payload;
};
struct Side : virtual Root {
  int extra;
};
struct Outer : virtual Arm, virtual Side {
  int last;
};
void raise(Arm *p) { throw p; }
int main() {
  Outer d{};
  d.value = 31;
  try {
    raise(&d);
  } catch (Root *p) {
    if (p != static_cast<Root *>(&d))
      return 1;
    p->value += 11;
  }
  try {
    raise(nullptr);
  } catch (Root *p) {
    if (p)
      return 2;
  }
  try {
    throw d;
  } catch (const Root &r) {
    return r.value;
  }
  return 3;
}
