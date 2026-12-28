/* cf-test
purpose = "A shared root can precede both intermediate virtual bases in an array element."
clauses = ["class.mi", "conv.ptr", "class.derived"]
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
Root *through(Arm *p) { return p; }
int main() {
  Outer o[2]{};
  Arm *l = &o[1];
  Side *r = &o[1];
  l->prefix = 9;
  r->value = 29;
  o[1].last = 4;
  if (through(nullptr) || through(l) != static_cast<Root *>(r) ||
      through(l) != static_cast<Root *>(&o[1]))
    return 1;
  if (o[0].value || o[0].prefix || o[0].last)
    return 2;
  return l->value + o[1].prefix + o[1].last;
}
