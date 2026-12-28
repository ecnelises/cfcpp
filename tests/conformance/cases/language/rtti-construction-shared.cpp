/* cf-test
purpose = "Cross-casts between virtual bases in a constructor and destructor must follow the links installed by the outer class."
clauses = ["expr.dynamic.cast", "class.mi", "class.cdtor"]
mode = "run"
result = 42
*/
int n;
struct V { virtual int f() { return 1; } };
struct W { virtual int g() { return 2; } };
struct Link : virtual V, virtual W {
  bool both(V *left, W *right) {
    return dynamic_cast<W *>(left) == right &&
           dynamic_cast<V *>(right) == left &&
           dynamic_cast<Link *>(right) == this;
  }
  Link() { if (both(this, this)) n += 25; }
  ~Link() { if (both(this, this)) n += 17; }
};
struct Outer : Link { int more[7]; };
int main() {
  {
    Outer obj;
    if (!obj.both(&obj, &obj)) return 1;
  }
  return n;
}
