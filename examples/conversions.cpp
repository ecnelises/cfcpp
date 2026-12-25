// Inspect the implicit conversion steps with --trace-semantics.
struct Number {
  short n;
  operator short() const { return n; }
  explicit operator bool() const { return n != 0; }
};

int read(const int &value) { return value; }

int main() {
  Number number{40};
  int delta = 2;
  const int *extra = &delta;
  int promoted = number;
  if (number)
    return read(promoted + *extra);
  return 0;
}
