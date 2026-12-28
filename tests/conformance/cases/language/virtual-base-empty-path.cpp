/* cf-test
purpose = "Follow the requested virtual base when the same arm appears with different placement of the two shared bases."
clauses = ["class.mi", "conv.ptr", "dcl.init.ref"]
mode = "run"
result = 42
*/
struct Empty {};
struct Root {
  int n;
};
struct Arm : virtual Empty, virtual Root {
  int a;
};
// The order of the two shared bases differs in the complete objects.
struct Reversed : virtual Root, Arm {
  int b;
};
struct Split : virtual Empty, virtual Arm {
  int c;
};
Root *root(Arm *a) { return a; }
Empty *tag(Arm *a) { return a; }
int read(Arm &a) {
  Root &r = a;
  return r.n + a.a;
}
int main() {
  Reversed d[2]{};
  Arm a{};
  Split s{};
  d[1].a = 10;
  d[1].n = 32;
  d[1].b = 12;
  if (root(&d[1]) != static_cast<Root *>(&d[1]) ||
      tag(&d[1]) != static_cast<Empty *>(&d[1]))
    return 1;
  if (read(d[1]) != 42 || d[0].n)
    return 2;
  if (root(&s) != static_cast<Root *>(&s) ||
      tag(&s) != static_cast<Empty *>(&s))
    return 3;
  if (root(nullptr) || tag(nullptr))
    return 4;
  a.n = 23;
  a.a = 19;
  return read(a);
}
