// The initial declaration is not explicitly virtual. DLL linkage must
// follow the final decorated name once layout discovers the override.
#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

struct Base {
  int value = 12;
  virtual int step(int) const = 0;
  virtual int step(double) const = 0;
  virtual int update(int) = 0;
};
struct Counter : Base {
  API int step(int) const override;
  API int step(double) const final;
  API int update(int);
  API int plain(int) const;
};
#ifdef PROVIDER
int Counter::step(int n) const { return value + n; }
int Counter::step(double n) const { return value + int(n) + 1; }
int Counter::update(int n) { return value += n; }
int Counter::plain(int n) const { return value - n; }
#else
int use(Base &x) {
  if (x.step(2) != 14 || x.step(2.5) != 15)
    return 1;
  return x.update(20);
}
int main() {
  Counter c;
  if (use(c) != 32 || c.value != 32)
    return 1;
  if (c.Counter::step(2) != 34 || c.Counter::step(2.5) != 35)
    return 2;
  return c.plain(2) + c.step(-20);
}
#endif
