export module ptr_ref_templates;
export extern int counter;
export int counter = 40;
export template <const int *P = nullptr> struct PtrTag {
  int delta = 2;
};
export template <int &R> struct RefTag {
  int extra = 2;
};
export template <int &R> using RefAlias = RefTag<R>;
export using BoundPtr = PtrTag<&counter>;
export using NullPtr = PtrTag<>;
export using BoundRef = RefTag<counter>;
export int read_tags(BoundPtr p, BoundRef r, NullPtr n) {
  return counter + p.delta + r.extra - n.delta;
}
