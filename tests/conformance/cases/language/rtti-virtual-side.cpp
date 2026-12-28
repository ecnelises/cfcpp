/* cf-test
purpose = "A class with two vbptrs reaches a non-polymorphic virtual base through either arm."
clauses = ["expr.dynamic.cast", "class.mi"]
mode = "run"
result = 42
*/
struct First {
  virtual int f() { return 20; }
};
struct Plain {
  int n = 22;
};
struct Second : virtual Plain {
  virtual int g() { return n; }
};
struct Third : virtual First {
  int a = 2;
};
struct Join : Second, Third {
  int f() override { return 20; }
};
int read(Third *t, Second *s) {
  if (dynamic_cast<Second *>(t) != s || dynamic_cast<Third *>(s) != t)
    return 1;
  if (dynamic_cast<Plain *>(t) != static_cast<Plain *>(s))
    return 2;
  if (dynamic_cast<void *>(t) != dynamic_cast<void *>(s))
    return 3;
  return dynamic_cast<First *>(s)->f() + dynamic_cast<Plain &>(*t).n;
}
int main() {
  Join j;
  return read(&j, &j);
}
