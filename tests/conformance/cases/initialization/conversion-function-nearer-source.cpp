/* cf-test
purpose = "Prefer the nearer source of a conversion function when the destination is fixed, reversing the direction for member pointers."
clauses = ["over.ics.rank", "over.match.best", "class.conv.fct", "conv.mem"]
mode = "run"
result = 42
*/
struct Root { int value = 0; };
struct Mid : Root { int member = 42; };
struct Leaf : Mid {};
struct Pointers {
  Mid x;
  Leaf y;
  operator Leaf *() { return &y; }
  operator Mid *() { return &x; }
};
struct References {
  Mid x;
  Leaf y;
  operator Mid &() { return x; }
  operator Leaf &() { return y; }
};
struct Slices {
  operator Leaf() { return Leaf{{{1}, 0}}; }
  operator Mid() { return Mid{{42}, 0}; }
};
struct Members {
  using A = int Root::*;
  using B = int Mid::*;
  operator A() { return &Root::value; }
  operator B() { return &Mid::member; }
};
int main() {
  Pointers p;
  const Root *base = p;
  const void *address = p;
  if (base != &p.x || address != &p.x) return 1;
  References r;
  const Root &ref = r;
  if (&ref != &r.x) return 2;
  Root value = Slices{};
  if (value.value != 42) return 3;
  int Leaf::*field = Members{};
  Leaf leaf;
  return leaf.*field;
}
