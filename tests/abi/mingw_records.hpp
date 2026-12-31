// This header is compiled on both sides of the MinGW C++ ABI test.
// OWN and PEER name the current compiler's and the other compiler's methods.
struct Made {
  int n;
  explicit Made(int v) : n(v) {}
};
struct Assign {
  int n;
  Assign &operator=(const Assign &r) {
    n = r.n;
    return *this;
  }
};
struct MoveOnly {
  int n;
  explicit MoveOnly(int v) : n(v) {}
  MoveOnly(MoveOnly &&) = default;
};
struct Tracked {
  int n;
  ~Tracked() {}
};
struct Nontrivial {
  int n;
  explicit Nontrivial(int v) : n(v) {}
  Nontrivial(const Nontrivial &r) : n(r.n + 1) {}
};
struct Receiver {
  int base;
  Pair cf_sum(int) const;
  Pair ref_sum(int) const;
  Large cf_wide(int) const;
  Large ref_wide(int) const;
};
Pair Receiver::OWN(sum)(int n) const { return {base, n + base}; }
Large Receiver::OWN(wide)(int n) const { return {base + n, n, base}; }
Made PEER(add)(Made);
Made OWN(add)(Made x) { return Made(x.n + 3); }
Assign PEER(set)(Assign);
Assign OWN(set)(Assign x) { return {x.n + 5}; }
MoveOnly PEER(move)(MoveOnly);
MoveOnly OWN(move)(MoveOnly x) { return MoveOnly(x.n + 7); }
Tracked PEER(track)(Tracked);
Tracked OWN(track)(Tracked x) { return {x.n + 9}; }
Nontrivial PEER(copy)(Nontrivial);
Nontrivial OWN(copy)(Nontrivial x) { return Nontrivial(x.n + 11); }
int OWN(class_calls)() {
  Receiver obj{17};
  Pair p = obj.PEER(sum)(6);
  if (p.x != 17 || p.y != 23)
    return 1;
  Large t = obj.PEER(wide)(4);
  if (t.x != 21 || t.y != 4 || t.z != 17)
    return 2;
  if (PEER(add)(Made{2}).n != 5)
    return 3;
  if (PEER(set)(Assign{2}).n != 7)
    return 4;
  if (PEER(move)(MoveOnly{2}).n != 9)
    return 5;
  if (PEER(track)(Tracked{2}).n != 11)
    return 6;
  Nontrivial n(2);
  if (PEER(copy)(n).n != 14)
    return 7;
  auto small = &Receiver::PEER(sum);
  auto wide = &Receiver::PEER(wide);
  if ((obj.*small)(2).y != 19 || (obj.*wide)(3).x != 20)
    return 8;
  auto add = &PEER(add);
  if (add(Made{11}).n != 14)
    return 9;
  return 0;
}
