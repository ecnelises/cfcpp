export module named.cls;
export namespace wire {
struct A {
  int n;
  int get() const;
};
int probe(const A *p) { return p->get(); }
} // namespace wire
int wire::A::get() const { return n; }
