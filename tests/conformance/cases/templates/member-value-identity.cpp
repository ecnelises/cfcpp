/* cf-test
purpose = "Keep null data member template arguments distinct from the first field and preserve repeated method identities."
clauses = ["temp.type", "temp.arg.nontype", "expr.eq"]
mode = "run"
result = 42
*/
struct Record {
  int x;
  int y;
  int add(int n) const { return x + n; }
  int sub(int n) const { return y - n; }
};
template <int Record::*P> int load(Record &r) {
  if (P)
    return r.*P;
  return -1;
}
template <auto A, auto B> int sum(Record &r) {
  return (r.*A)(2) + (r.*B)(1);
}
int main() {
  Record r{12, 29};
  if (load<&Record::x>(r) != 12 || load<nullptr>(r) != -1 ||
      load<&Record::y>(r) != 29)
    return 1;
  if (sum<&Record::add, &Record::add>(r) != 27)
    return 2;
  return sum<&Record::add, &Record::sub>(r);
}
