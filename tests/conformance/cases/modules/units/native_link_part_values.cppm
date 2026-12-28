export module interop.part:values;
export namespace values {
struct Quantity {
  int n;
};
int value(Quantity q) { return q.n + 2; }
} // namespace values
