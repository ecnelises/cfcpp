// Built with the caller and provider exchanged between MSVC and cfcpp.
struct Result { long long x, y; };
struct Primary {
  virtual int first(int n) const = 0;
  virtual double scale(double n) = 0;
  virtual Result pair(int n, long long m, int add, int tail) const = 0;
};
struct Secondary {
  virtual int value() const = 0;
  virtual Result both(int n, long long m, int add, int tail) const = 0;
  virtual void set(int) = 0;
};
struct Derived : Primary, Secondary {
  int n;
  explicit Derived(int x) : n(x) {}
  int first(int x) const override { return n + x; }
  double scale(double x) override { return n * x; }
  Result pair(int x, long long m, int add, int tail) const override {
    return {n + x + m, n + add + tail};
  }
  int value() const override { return n; }
  Result both(int x, long long m, int add, int tail) const override {
    return {n + x - m, n + add - tail};
  }
  void set(int x) override { n = x; }
};

int use(Primary &, Secondary &);
int drive(int);

#ifdef PROVIDER
int drive(int n) {
  Derived d(n);
  return use(d, d);
}
#else
int use(Primary &a, Secondary &b) {
  if (a.first(11) != 42 || a.scale(1.5) != 46.5) return 1;
  Result p = a.pair(2, 9, 4, 8);
  if (p.x != 42 || p.y != 43) return 2;
  if (b.value() != 31) return 3;
  Result q = b.both(20, 9, 15, 4);
  if (q.x != 42 || q.y != 42) return 4;
  b.set(41);
  return a.first(1);
}
int main() { return drive(31); }
#endif
