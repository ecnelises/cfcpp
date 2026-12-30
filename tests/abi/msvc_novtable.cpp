struct __declspec(novtable) Interface {
  int tag;
  Interface(int n) : tag(n) {}
  virtual int read() const = 0;
  virtual ~Interface() {}
};
struct Service final : Interface {
  Service(int n) : Interface(n) {}
  int read() const override { return tag + 1; }
};
int check(const Interface &value);
#ifdef PROVIDER
int check(const Interface &value) { return value.read(); }
#else
int main() {
  Service s(41);
  return check(s);
}
#endif
