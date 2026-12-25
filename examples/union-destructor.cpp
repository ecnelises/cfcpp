union Init {
  int n = 21;
  long other;
};
union Number {
  Number(int n) : n(n) {}
  int n;
};
int main() {
  Init a;
  Number b(21);
  return a.n + b.n;
}
