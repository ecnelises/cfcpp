// Compare grouped overloads and inherited slots with an independently
// compiled caller. All calls use the provider's object and definitions.
struct Base {
  int step(short) const;
  virtual int first() const = 0;
  virtual int select(int) const = 0;
  virtual int trail() const = 0;
  virtual int step(int) const = 0;
  virtual int select(char) const = 0;
};
struct Side {
  virtual int read() const = 0;
  virtual int common(int) const = 0;
};
struct Third {
  virtual int common(int) const = 0;
};
struct Value : Base, Side, Third {
  int n;
  explicit Value(int i) : n(i) {}
  int read() const override;
  int first() const override;
  int select(int) const override;
  int trail() const override;
  int step(int) const override;
  int select(char) const override;
  virtual int extra(int) const;
  virtual int select(long long) const;
  virtual int read(int) const;
  virtual int other() const;
  virtual int extra(char) const;
  int common(int) const override;
};

int inspect(Base &, Side &, Third &, Value &);
int drive(int);
#ifdef PROVIDER
int Value::read() const { return n; }
int Value::first() const { return n + 1; }
int Value::select(int x) const { return n + x; }
int Value::trail() const { return n + 2; }
int Value::step(int x) const { return n + x + 3; }
int Value::select(char x) const { return n - x; }
int Value::extra(int x) const { return n + x + 4; }
int Value::select(long long x) const { return n - int(x) + 5; }
int Value::read(int x) const { return n + x + 6; }
int Value::other() const { return n + 7; }
int Value::extra(char x) const { return n - x + 8; }
int Value::common(int x) const { return n + x + 9; }
int drive(int x) {
  Value v(x);
  return inspect(v, v, v, v);
}
#else
int inspect(Base &b, Side &s, Third &t, Value &v) {
  if (b.step(3) != 36 || b.first() != 31 || b.trail() != 32) return 1;
  if (b.select(5) != 35 || b.select(' ') != -2) return 2;
  if (s.read() != 30 || v.read() != 30 || v.Value::read() != 30) return 3;
  if (s.common(3) != 42 || t.common(3) != 42 || v.common(3) != 42) return 4;
  if (v.extra(1) != 35 || v.extra(' ') != 6 || v.other() != 37) return 5;
  if (v.select(7LL) != 28 || v.read(4) != 40) return 6;
  return v.Value::common(3);
}
int main() { return drive(30); }
#endif
