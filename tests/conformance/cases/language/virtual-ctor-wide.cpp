/* cf-test
purpose = "Preserve stack and floating arguments when choosing the complete constructor."
clauses = ["class.mi", "class.base.init"]
mode = "run"
result = 42
*/
struct Root {
  int x;
};
struct A : virtual Root {
  int sum;
  A(int a, double b, int c, long long d, double e, int f)
      : Root{a}, sum(x + int(b) + c + int(d) + int(e) + f) {}
};
struct Last : A {
  int pad[7]{};
  Last() : Root{10}, A(9, 2., 3, 4, 5., 6) {}
};
int main() {
  A direct(2, 1., 2, 3, 2., 2);
  Last last;
  if (direct.sum != 12 || last.x != 10)
    return 1;
  return direct.sum + last.sum;
}
