/* cf-test
purpose = "Construct virtual bases first and destroy each exactly once in reverse order."
clauses = ["class.mi","class.base.init","class.dtor"]
mode = "run"
result = 42
*/
int trace = 0;
void push(int n) { trace = trace * 10 + n; }
struct V {
  V() { push(1); }
  ~V() { push(8); }
};
struct L : virtual V {
  L() { push(2); }
  ~L() { push(7); }
};
struct R : virtual V {
  R() { push(3); }
  ~R() { push(6); }
};
struct D : L, R {
  D() { push(4); }
  ~D() { push(5); }
};
int main() {
  {
    D d;
  }
  return trace == 12345678 ? 42 : 1;
}
